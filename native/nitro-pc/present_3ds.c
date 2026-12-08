/* Sortie et entrees sur Nintendo 3DS, a la place de present.c (pas de launcher ni de memoire partagee) :
 * les deux ecrans DS agrandis en 320x240 par la GPU (--cpu : tels quels au centre des ecrans de la 3DS), les boutons
 * de la 3DS sur ceux du DS (memes bits 0 a 11), l'ecran tactile du bas sur celui du DS.
 * Le fil de rendu (gfx.c) appelle present_back / present_flip ; le fil du jeu appelle present_frame a chaque VBlank.
 * Seul le fil de rendu touche aux tampons d'image de libctru, apres gfxInitDefault dans present_init. */
#if !defined(__3DS__)
#error "present_3ds.c : Nintendo 3DS seulement"
#endif

#define u8 ctru_u8
#define u16 ctru_u16
#define u32 ctru_u32
#define u64 ctru_u64
#define s8 ctru_s8
#define s16 ctru_s16
#define s32 ctru_s32
#define s64 ctru_s64
#include <3ds.h>
#include <citro3d.h>
#undef u8
#undef u16
#undef u32
#undef u64
#undef s8
#undef s16
#undef s32
#undef s64

#include "nitro.h"

/* images du rendu (gfx.c) : deux jeux de deux ecrans, RGBA 8 bits, lignes de PRESENT_W pixels */
#define PRESENT_W 256
#define PRESENT_H 192
#define TOP_W 400
#define BOTTOM_W 320
#define SCREEN_H 240

#define STRIDE NDS_FRAME_W /* lignes des images de gfx.c (FRAME_STRIDE) */
static u32 frames[2][2][STRIDE * PRESENT_H];
static int back_set;
static volatile u32 flips;
static volatile u32 keys_now;
static volatile int touch_down, touch_x, touch_y;
static int lang_fr;
static u32 max_frames, dump_every;
/* --autokeys image:touches,... (args.txt) : touches DS (bits de KEYINPUT, Start = 8, A = 1) tenues 6 images, pour les essais */
static u32 auto_at[16], auto_keys[16], auto_n;

/* Presentation par la GPU (citro3d), sauf --cpu : chaque ecran DS devient une texture 256x256, dessinee en 320x240
 * (4:3, filtrage bilineaire ; --sharp : au plus proche) au centre de l'ecran du haut et sur tout l'ecran du bas. */
static int use_cpu, sharp;
static C3D_RenderTarget *target_top, *target_bottom;
static C3D_Tex tex_screen[2];
static u32 *upload; /* memoire lineaire : image 256x256 en RGBA8 de la GPU, avant le passage en tuiles */
static DVLB_s *shader_dvlb;
static shaderProgram_s shader;
static int u_projection;
static C3D_Mtx proj_top, proj_bottom;
typedef struct { float x, y, z, u, v; } QuadVtx;
static QuadVtx *quad; /* memoire lineaire : 2 quadrilateres (haut, bas) en bandes de 4 sommets */

#include "present_3ds_v.h"

#define DISPLAY_FLAGS (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | \
                       GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | \
                       GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))
#define TEXTURE_FLAGS (GX_TRANSFER_FLIP_VERT(1) | GX_TRANSFER_OUT_TILED(1) | GX_TRANSFER_RAW_COPY(0) | \
                       GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGBA8) | \
                       GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

static void set_quad(QuadVtx *q, float x0, float y0, float x1, float y1) {
    /* FLIP_VERT : la ligne 0 de l'image est en haut de la texture (t = 1), la ligne 191 a t = 64/256 */
    const float t_top = 0.0f, t_bottom = (float)PRESENT_H / 256.0f, s_right = (float)PRESENT_W / 256.0f;
    q[0] = (QuadVtx){x0, y0, 0.5f, 0.0f, t_top};
    q[1] = (QuadVtx){x0, y1, 0.5f, 0.0f, t_bottom};
    q[2] = (QuadVtx){x1, y0, 0.5f, s_right, t_top};
    q[3] = (QuadVtx){x1, y1, 0.5f, s_right, t_bottom};
}

static void gpu_init(void) {
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    target_top = C3D_RenderTargetCreate(SCREEN_H, TOP_W, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    target_bottom = C3D_RenderTargetCreate(SCREEN_H, BOTTOM_W, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    C3D_RenderTargetSetOutput(target_top, GFX_TOP, GFX_LEFT, DISPLAY_FLAGS);
    C3D_RenderTargetSetOutput(target_bottom, GFX_BOTTOM, GFX_LEFT, DISPLAY_FLAGS);

    shader_dvlb = DVLB_ParseFile((ctru_u32 *)present_3ds_v, sizeof present_3ds_v);
    shaderProgramInit(&shader);
    shaderProgramSetVsh(&shader, &shader_dvlb->DVLE[0]);
    C3D_BindProgram(&shader);
    u_projection = shaderInstanceGetUniformLocation(shader.vertexShader, "projection");

    C3D_AttrInfo *attr = C3D_GetAttrInfo();
    AttrInfo_Init(attr);
    AttrInfo_AddLoader(attr, 0, GPU_FLOAT, 3); /* position */
    AttrInfo_AddLoader(attr, 1, GPU_FLOAT, 2); /* texture */

    /* 0,0 en haut a gauche, en pixels de l'ecran (Tilt : les ecrans de la 3DS sont tournes) */
    Mtx_OrthoTilt(&proj_top, 0.0f, TOP_W, SCREEN_H, 0.0f, 0.0f, 1.0f, true);
    Mtx_OrthoTilt(&proj_bottom, 0.0f, BOTTOM_W, SCREEN_H, 0.0f, 0.0f, 1.0f, true);

    quad = linearAlloc(sizeof(QuadVtx) * 8);
    set_quad(quad, (TOP_W - 320) / 2.0f, 0.0f, (TOP_W + 320) / 2.0f, SCREEN_H);
    set_quad(quad + 4, 0.0f, 0.0f, BOTTOM_W, SCREEN_H);
    GSPGPU_FlushDataCache(quad, sizeof(QuadVtx) * 8);
    C3D_BufInfo *buf = C3D_GetBufInfo();
    BufInfo_Init(buf);
    BufInfo_Add(buf, quad, sizeof(QuadVtx), 2, 0x10);

    upload = linearAlloc(256 * 256 * 4);
    nds_zero(upload, 256 * 256 * 4);
    for (int i = 0; i < 2; i++) {
        C3D_TexInit(&tex_screen[i], 256, 256, GPU_RGBA8);
        GPU_TEXTURE_FILTER_PARAM f = sharp ? GPU_NEAREST : GPU_LINEAR;
        C3D_TexSetFilter(&tex_screen[i], f, f);
        C3D_TexSetWrap(&tex_screen[i], GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
    }

    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, 0, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_CullFace(GPU_CULL_NONE);
}

/* une image de gfx.c (octets R, G, B, A) dans la texture : RGBA8 de la GPU veut A, B, G, R, puis le passage en tuiles */
static void gpu_upload(C3D_Tex *tex, const u32 *src) {
    for (int y = 0; y < PRESENT_H; y++) {
        const u32 *s = src + y * STRIDE;
        u32 *d = upload + y * 256;
        for (int x = 0; x < PRESENT_W; x++) d[x] = __builtin_bswap32(s[x]);
    }
    GSPGPU_FlushDataCache(upload, 256 * PRESENT_H * 4);
    C3D_SyncDisplayTransfer((ctru_u32 *)upload, GX_BUFFER_DIM(256, 256), tex->data, GX_BUFFER_DIM(256, 256), TEXTURE_FLAGS);
}

/* --dumpfb n : ce que montrent vraiment les ecrans de la 3DS (sortie de la GPU), toutes les n images dessinees, en BMP
 * 400x480 (haut, puis bas centre) : fb_XXXXXX.bmp. Lit le tampon que libctru va redonner, donc une image d'avance. */
static u32 dumpfb_every;

static void dump_fb(u32 frame) {
    enum { W = TOP_W, H = SCREEN_H * 2 };
    static u8 file[54 + W * 3 * H];
    u8 *d = file;
    nds_zero(d, sizeof file);
    d[0] = 'B'; d[1] = 'M';
    *(u32 *)(d + 2) = sizeof file; *(u32 *)(d + 10) = 54; *(u32 *)(d + 14) = 40;
    *(u32 *)(d + 18) = W; *(u32 *)(d + 22) = H;
    *(u16 *)(d + 26) = 1; *(u16 *)(d + 28) = 24;
    for (int s = 0; s < 2; s++) {
        int sw = s ? BOTTOM_W : TOP_W, ox = s ? (TOP_W - BOTTOM_W) / 2 : 0;
        const u8 *fb = gfxGetFramebuffer(s ? GFX_BOTTOM : GFX_TOP, GFX_LEFT, 0, 0); /* BGR8, colonnes de 240 de bas en haut */
        for (int y = 0; y < SCREEN_H; y++)
            for (int x = 0; x < sw; x++) {
                const u8 *p = fb + (x * SCREEN_H + (SCREEN_H - 1 - y)) * 3;
                int row = H - 1 - (s * SCREEN_H + y); /* BMP : de bas en haut */
                u8 *o = d + 54 + (row * W + ox + x) * 3;
                o[0] = p[0]; o[1] = p[1]; o[2] = p[2];
            }
    }
    char name[32] = "fb_000000.bmp";
    for (int i = 8, v = (int)frame; i >= 3; i--, v /= 10) name[i] = (char)('0' + v % 10);
    os_file_save(name, file, sizeof file);
}

static void gpu_present(const u32 *top, const u32 *bottom) {
    static int ready;
    if (!ready) { gpu_init(); ready = 1; }
    if (dumpfb_every && flips % dumpfb_every == dumpfb_every - 1) dump_fb(flips);
    gpu_upload(&tex_screen[0], top);
    gpu_upload(&tex_screen[1], bottom);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C3D_RenderTargetClear(target_top, C3D_CLEAR_ALL, 0x000000FF, 0);
    C3D_RenderTargetClear(target_bottom, C3D_CLEAR_ALL, 0x000000FF, 0);
    C3D_FrameDrawOn(target_top);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, u_projection, &proj_top);
    C3D_TexBind(0, &tex_screen[0]);
    C3D_DrawArrays(GPU_TRIANGLE_STRIP, 0, 4);
    C3D_FrameDrawOn(target_bottom);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, u_projection, &proj_bottom);
    C3D_TexBind(0, &tex_screen[1]);
    C3D_DrawArrays(GPU_TRIANGLE_STRIP, 4, 4);
    C3D_FrameEnd(0);
}

void present_init(void) {
    const char *v;
    use_cpu = nds_arg("--cpu", 0);
    sharp = nds_arg("--sharp", 0);
    gfxInitDefault();
    if (use_cpu) {
        gfxSetScreenFormat(GFX_TOP, GSP_RGBA8_OES);
        gfxSetScreenFormat(GFX_BOTTOM, GSP_RGBA8_OES);
        gfxSetDoubleBuffering(GFX_TOP, true);
        gfxSetDoubleBuffering(GFX_BOTTOM, true);
    }
    if (nds_arg("--lang", &v) && v) lang_fr = v[0] == 'f';
    if (nds_arg("--frames", &v) && v) { while (*v) max_frames = max_frames * 10 + *v++ - '0'; }
    if (nds_arg("--dump", &v) && v) { while (*v) dump_every = dump_every * 10 + *v++ - '0'; }
    if (nds_arg("--dumpfb", &v) && v) { while (*v) dumpfb_every = dumpfb_every * 10 + *v++ - '0'; }
    if (nds_arg("--autokeys", &v) && v)
        while (*v && auto_n < 16) {
            u32 f = 0, k = 0;
            while (*v >= '0' && *v <= '9') f = f * 10 + *v++ - '0';
            if (*v == ':') v++;
            while (*v >= '0' && *v <= '9') k = k * 10 + *v++ - '0';
            if (*v == ',') v++;
            auto_at[auto_n] = f;
            auto_keys[auto_n++] = k;
        }
}

void present_config(int *scale, int *ds_width) {
    *scale = 1;
    *ds_width = PRESENT_W;
}

void present_back(u32 **top, u32 **bottom) {
    *top = frames[back_set][0];
    *bottom = frames[back_set][1];
}

/* Les tampons de la 3DS sont tournes : colonne par colonne, de bas en haut (240 pixels par colonne de l'ecran).
 * Le rendu donne les octets R, G, B, A (comme la memoire partagee du launcher) ; RGBA8 de la GPU veut A, B, G, R. */
static void blit(gfxScreen_t screen, int screen_w, const u32 *src) {
    u32 *fb = (u32 *)gfxGetFramebuffer(screen, GFX_LEFT, 0, 0);
    int ox = (screen_w - PRESENT_W) / 2, oy = (SCREEN_H - PRESENT_H) / 2;
    for (int x = 0; x < PRESENT_W; x++) {
        u32 *col = fb + (ox + x) * SCREEN_H + (SCREEN_H - 1 - oy);
        const u32 *s = src + x;
        for (int y = 0; y < PRESENT_H; y++, s += STRIDE) col[-y] = __builtin_bswap32(*s);
    }
}

/* --dump n (args.txt) : les deux ecrans en BMP toutes les n images dans OS_3DS_DIR (dump_<image>.bmp), pour verifier
 * le rendu sans regarder l'ecran (emulateur sans fenetre, essais automatiques) */
static void dump_bmp(u32 frame, const u32 *top, const u32 *bottom) {
    static u8 file[54 + PRESENT_W * 3 * PRESENT_H * 2];
    u8 *d = file;
    nds_zero(d, 54);
    d[0] = 'B'; d[1] = 'M';
    *(u32 *)(d + 2) = sizeof file; *(u32 *)(d + 10) = 54; *(u32 *)(d + 14) = 40;
    *(u32 *)(d + 18) = PRESENT_W; *(u32 *)(d + 22) = PRESENT_H * 2;
    *(u16 *)(d + 26) = 1; *(u16 *)(d + 28) = 24;
    u8 *p = d + 54;
    for (int y = PRESENT_H * 2 - 1; y >= 0; y--) {
        const u32 *line = y < PRESENT_H ? top + y * STRIDE : bottom + (y - PRESENT_H) * STRIDE;
        for (int x = 0; x < PRESENT_W; x++, p += 3) {
            u32 c = line[x];
            p[0] = (u8)(c >> 16); p[1] = (u8)(c >> 8); p[2] = (u8)c;
        }
    }
    char name[32] = "dump_000000.bmp";
    for (int i = 10, v = (int)frame; i >= 5; i--, v /= 10) name[i] = (char)('0' + v % 10);
    os_file_save(name, file, sizeof file);
}

void present_flip(int w, int h, u32 frame) {
    if (nds_cb.present) nds_mods_present(frames[back_set][0], frames[back_set][1], w, h, STRIDE);
    if (dump_every && flips % dump_every == 0) dump_bmp(frame, frames[back_set][0], frames[back_set][1]); /* toutes les n images dessinees */
    if (use_cpu) {
        blit(GFX_TOP, TOP_W, frames[back_set][0]);
        blit(GFX_BOTTOM, BOTTOM_W, frames[back_set][1]);
        gfxFlushBuffers();
        gfxSwapBuffers();
    } else {
        gpu_present(frames[back_set][0], frames[back_set][1]);
    }
    back_set = !back_set;
    flips++;
}

void present_frame(void) {
    if (!aptMainLoop()) os_exit(0); /* HOME puis fermer, ou extinction */
    if (dump_every && nds_frame % 200 == 0)
        nds_log("image %u, %u dessinees : dispA=%x dispB=%x brA=%x brB=%x pow=%x vram=%x %x bg0A=%x bg0B=%x", nds_frame, flips,
                REG32(IO), REG32(IO + 0x1000), REG16(IO + 0x6C), REG16(IO + 0x106C), REG16(IO + 0x304), REG32(IO + 0x240),
                REG32(IO + 0x244), REG16(IO + 8), REG16(IO + 0x1008));
    hidScanInput();
    u32 held = (u32)hidKeysHeld();
    keys_now = held & 0xFFF; /* A B Select Start Droite Gauche Haut Bas R L X Y : memes bits que le DS */
    for (u32 i = 0; i < auto_n; i++)
        if (nds_frame - auto_at[i] < 6) keys_now |= auto_keys[i];
    if (held & KEY_TOUCH) {
        touchPosition t;
        hidTouchRead(&t);
        /* --cpu : l'ecran DS au centre ; GPU : etire sur les 320x240 de l'ecran du bas */
        int x = use_cpu ? (int)t.px - (BOTTOM_W - PRESENT_W) / 2 : (int)t.px * PRESENT_W / BOTTOM_W;
        int y = use_cpu ? (int)t.py - (SCREEN_H - PRESENT_H) / 2 : (int)t.py * PRESENT_H / SCREEN_H;
        touch_down = x >= 0 && x < PRESENT_W && y >= 0 && y < PRESENT_H;
        if (touch_down) { touch_x = x; touch_y = y; }
    } else {
        touch_down = 0;
    }
    {
        u32 xy = 0x2C00; /* X = bit 10, Y = bit 11, debogage = bit 13 : relaches a 1 ; bit 15 a 0 = couvercle ouvert */
        u32 for_game = nds_mods_input_taken ? 0 : keys_now;
        if (for_game & (1 << 10)) xy &= ~(1u << 10);
        if (for_game & (1 << 11)) xy &= ~(1u << 11);
        REG16(0x027FFFA8u) = (u16)xy;
        REG16(0x027FFFAAu) = (u16)((touch_x & 0xFFF) | ((touch_y & 0xF) << 12));
        REG16(0x027FFFACu) = (u16)(((touch_y >> 4) & 0xFF) | (touch_down ? 0x100 : 0));
    }
    if (max_frames && nds_frame >= max_frames) {
        nds_log("%u images, %u dessinees", nds_frame, flips);
        os_exit(0);
    }
}

void present_notice(const char *text, u32 ms) { nds_log("message : %s", text); }
u32 present_keys(void) { return nds_mods_input_taken ? 0 : keys_now & 0x3FF; }
u32 present_pad(void) { return keys_now & 0xFFF; }

void present_input_extra(u32 *buttons, int *wheel, u32 *keys) {
    *buttons = 0;
    *wheel = 0;
    for (int i = 0; i < 8; i++) keys[i] = 0;
}

const char *present_language(void) { return lang_fr ? "fr" : "en"; }
u32 present_window_flags(void) { return 0; }
void present_flags_changed(void) {}
void present_mouse(int *x, int *y) { *x = *y = 0; }

/* coordonnees de l'ecran DS (0..255, 0..191) */
void present_touch(int *down, int *x, int *y) {
    *down = touch_down;
    *x = touch_x;
    *y = touch_y;
}
