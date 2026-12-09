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
#include <dirent.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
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
/* --autotouch image:x:y,... : toucher l'ecran du bas (coordonnees DS) pendant 6 images */
static u32 touch_at[32], touch_px[32], touch_py[32], touch_n;

/* Presentation par la GPU (citro3d), sauf --cpu : chaque ecran DS devient une texture, dessinee en 320x240 (4:3) au centre
 * de l'ecran du haut et sur tout l'ecran du bas. Les pixels du DS y sont doubles (512x384) puis filtres : agrandis de 1,25
 * ils restent nets et reguliers, sans le flou du bilineaire direct (--smooth) ni les pixels inegaux du plus proche (--sharp).
 * La 3D du DS est dessinee par la GPU (sauf --cpu3d) a cette definition, entre deux couches 2D que gfx.c prepare
 * (present_back_layers), et en relief avec le curseur 3D : chaque oeil voit la scene decalee selon la profondeur. */
static int use_cpu, sharp, use_cpu3d, pre = 2; /* pre : pixels du DS doubles dans les textures 2D */
static C3D_RenderTarget *target_top, *target_right, *target_bottom;
static C3D_Tex tex_screen[2], tex_back[2];
static u32 *upload; /* memoire lineaire : image (256 pre)^2 en RGBA8 de la GPU, avant le passage en tuiles */
static DVLB_s *shader_dvlb, *shader3d_dvlb;
static shaderProgram_s shader, shader3d;
static int u_projection, u_mvp, u_stereo;
static C3D_Mtx proj_top, proj_bottom;
typedef struct { float x, y, z, u, v; } QuadVtx;
static QuadVtx *quad; /* memoire lineaire : 2 quadrilateres (haut, bas) en bandes de 4 sommets */

/* couches de gfx.c pour l'ecran qui montre la 3D : frames = dessus (alpha), layers_back = dessous */
static u32 layers_back[2][2][STRIDE * PRESENT_H];
static struct { int layered, keep; u32 bright_mode, bright; } screen_info[2][2];

#include "present_3ds_v.h"
#include "present_3ds_3d_v.h"

#define DISPLAY_FLAGS (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | \
                       GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | \
                       GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))
#define TEXTURE_FLAGS (GX_TRANSFER_FLIP_VERT(1) | GX_TRANSFER_OUT_TILED(1) | GX_TRANSFER_RAW_COPY(0) | \
                       GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGBA8) | \
                       GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

int present_gpu3d(void) { return !use_cpu && !use_cpu3d; }

void present_back_layers(u32 **top, u32 **bottom) {
    *top = layers_back[back_set][0];
    *bottom = layers_back[back_set][1];
}

void present_screen_info(int bottom, int layered, u32 bright_mode, u32 bright) {
    screen_info[back_set][bottom].layered = layered;
    screen_info[back_set][bottom].keep = 0;
    screen_info[back_set][bottom].bright_mode = bright_mode;
    screen_info[back_set][bottom].bright = bright;
}

/* les textures gardent l'image deja envoyee ; pas avec --dump, qui lit les images de gfx.c */
int present_screen_keep(int bottom) {
    if (dump_every) return 0;
    screen_info[back_set][bottom].keep = 1;
    return 1;
}

static void set_quad(QuadVtx *q, float x0, float y0, float x1, float y1) {
    /* FLIP_VERT : la ligne 0 de l'image se retrouve a t = 0 */
    const float t_top = 0.0f, t_bottom = (float)PRESENT_H / 256.0f, s_right = (float)PRESENT_W / 256.0f;
    q[0] = (QuadVtx){x0, y0, 0.5f, 0.0f, t_top};
    q[1] = (QuadVtx){x0, y1, 0.5f, 0.0f, t_bottom};
    q[2] = (QuadVtx){x1, y0, 0.5f, s_right, t_top};
    q[3] = (QuadVtx){x1, y1, 0.5f, s_right, t_bottom};
}

/* ------------------------------------------------------------------ 3D du DS par la GPU */
typedef struct { float x, y, z, w, r, g, b, a, s, t; } Vtx3;
#define MAX_VTX3 (NDS_MAX_POLYS * 8 * 3)
static Vtx3 *vtx3; /* memoire lineaire */
static int n_vtx3;
/* une suite de triangles qui se dessinent avec les memes reglages */
typedef struct { int start, count; C3D_Tex *tex; u8 mode, blend, depth_write, alpha_tex; } Batch;
static Batch batches[NDS_MAX_POLYS];
static int n_batches;
static float scene_w_sum;
static int scene_w_n;

/* textures du DS en textures de la GPU, retrouvees par l'adresse de leur image (gx_scene) */
#define TEXC 1024
static struct { const u32 *pixels; C3D_Tex tex; } texc[TEXC];
static u32 texc_gen;

static inline u32 morton8(u32 x, u32 y) {
    return (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2) | ((y & 4) << 3);
}

/* ------------------------------------------------------------------ textures de remplacement */
/* sims2/textures/XXXXXXXX.bmp (empreinte de la texture decodee, en hexadecimal) remplace la texture du jeu, a n'importe
 * quelle taille en puissance de deux jusqu'a 1024 (BMP 24 ou 32 bits, le 4e octet est l'alpha). --dumptex ecrit chaque
 * texture rencontree dans sims2/textures/dump/ sous ce nom : la copier dans textures/, l'agrandir, la retoucher.
 * Un paquet peut aussi etre livre dans le RomFS (romfs:/textures, CIA) ; la carte SD passe avant. */
#define TEX_DIR "sdmc:/3ds/sims2/textures"
#define TEX_ROMFS "romfs:/textures"
static int dumptex;
static u32 *pack, pack_n, *pack_rom, pack_rom_n, *dumped, dumped_n;

static u32 tex_hash(const u32 *t, int w, int h) {
    u32 x = 2166136261u ^ (u32)w * 31 ^ (u32)h * 131071;
    for (int i = 0; i < w * h; i++) x = (x ^ t[i]) * 16777619u;
    return x;
}

static int hex8(const char *n, u32 *out) {
    u32 v = 0;
    for (int i = 0; i < 8; i++) {
        char c = n[i];
        int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
        if (d < 0) return 0;
        v = v << 4 | (u32)d;
    }
    *out = v;
    return 1;
}

static int cmp_u32(const void *a, const void *b) { u32 x = *(const u32 *)a, y = *(const u32 *)b; return x < y ? -1 : x > y; }

static u32 *pack_scan(const char *dir, u32 *n) {
    u32 *list = 0, cap = 0;
    *n = 0;
    DIR *d = opendir(dir);
    if (!d) return 0;
    struct dirent *e;
    while ((e = readdir(d))) {
        u32 h;
        if (strlen(e->d_name) != 12 || strcasecmp(e->d_name + 8, ".bmp") || !hex8(e->d_name, &h)) continue;
        if (*n == cap) { cap = cap ? cap * 2 : 256; list = realloc(list, cap * 4); }
        list[(*n)++] = h;
    }
    closedir(d);
    if (*n) qsort(list, *n, 4, cmp_u32);
    return list;
}

static void pack_init(void) {
    pack = pack_scan(TEX_DIR, &pack_n);
    if (R_SUCCEEDED(romfsInit())) pack_rom = pack_scan(TEX_ROMFS, &pack_rom_n);
    if (pack_n || pack_rom_n) nds_log("textures de remplacement : %u (SD) + %u (RomFS)", pack_n, pack_rom_n);
    if (dumptex) {
        mkdir(TEX_DIR, 0777);
        mkdir(TEX_DIR "/dump", 0777);
        dumped = malloc(65536 * 4);
    }
}

static int pack_find(const u32 *list, u32 n, u32 h) {
    u32 lo = 0, hi = n;
    while (lo < hi) { u32 m = (lo + hi) / 2; if (list[m] < h) lo = m + 1; else if (list[m] > h) hi = m; else return 1; }
    return 0;
}

static u32 *bmp_load(const char *path, int *w, int *h) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    u8 hd[54];
    u32 *out = 0;
    if (fread(hd, 1, 54, f) == 54 && hd[0] == 'B' && hd[1] == 'M') {
        u32 off = *(u32 *)(hd + 10);
        s32 bw = *(s32 *)(hd + 18), bh = *(s32 *)(hd + 22);
        u32 bpp = *(u16 *)(hd + 28), comp = *(u32 *)(hd + 30);
        int top_down = bh < 0;
        if (top_down) bh = -bh;
        int pow2 = bw >= 8 && bh >= 8 && bw <= 1024 && bh <= 1024 && !(bw & (bw - 1)) && !(bh & (bh - 1));
        if (pow2 && (bpp == 24 || bpp == 32) && (comp == 0 || comp == 3)) {
            u32 stride = ((u32)bw * (bpp / 8) + 3) & ~3u;
            u8 *row = malloc(stride);
            out = malloc((size_t)bw * bh * 4);
            fseek(f, off, SEEK_SET);
            for (int y = 0; out && row && y < bh; y++) {
                if (fread(row, 1, stride, f) != stride) { free(out); out = 0; break; }
                u32 *o = out + (top_down ? y : bh - 1 - y) * bw;
                for (int x = 0; x < bw; x++) {
                    const u8 *p = row + x * (bpp / 8);
                    o[x] = p[2] | p[1] << 8 | p[0] << 16 | (u32)(bpp == 32 ? p[3] : 255) << 24;
                }
            }
            free(row);
            *w = bw;
            *h = bh;
        }
    }
    fclose(f);
    return out;
}

static void bmp_save(const char *path, const u32 *t, int w, int h) {
    u32 size = 54 + (u32)w * h * 4;
    u8 *file = malloc(size);
    if (!file) return;
    nds_zero(file, 54);
    file[0] = 'B'; file[1] = 'M';
    *(u32 *)(file + 2) = size; *(u32 *)(file + 10) = 54; *(u32 *)(file + 14) = 40;
    *(s32 *)(file + 18) = w; *(s32 *)(file + 22) = h;
    *(u16 *)(file + 26) = 1; *(u16 *)(file + 28) = 32;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            u32 c = t[(h - 1 - y) * w + x];
            u8 *o = file + 54 + (y * w + x) * 4;
            o[0] = (u8)(c >> 16); o[1] = (u8)(c >> 8); o[2] = (u8)c; o[3] = (u8)(c >> 24);
        }
    FILE *f = fopen(path, "wb");
    if (f) { fwrite(file, 1, size, f); fclose(f); }
    free(file);
}

static C3D_Tex *gpu_texture(const GxPoly *p, u32 gen) {
    if (gen != texc_gen) {
        for (int i = 0; i < TEXC; i++)
            if (texc[i].pixels) { C3D_TexDelete(&texc[i].tex); texc[i].pixels = 0; }
        texc_gen = gen;
    }
    u32 at = ((u32)(uptr)p->texels >> 4) * 2654435761u >> 22;
    for (int probe = 0; probe < TEXC; probe++, at = (at + 1) & (TEXC - 1)) {
        if (texc[at].pixels == p->texels) return &texc[at].tex;
        if (texc[at].pixels) continue;
        int w = p->tex_w, h = p->tex_h;
        const u32 *src = p->texels;
        u32 *repl = 0;
        if (pack_n || pack_rom_n || dumped) {
            u32 hash = tex_hash(src, w, h);
            char path[64];
            const char *dir = pack_find(pack, pack_n, hash) ? TEX_DIR : pack_find(pack_rom, pack_rom_n, hash) ? TEX_ROMFS : 0;
            if (dir) {
                snprintf(path, sizeof path, "%s/%08lx.bmp", dir, (unsigned long)hash);
                int rw, rh;
                repl = bmp_load(path, &rw, &rh);
                if (repl) { src = repl; w = rw; h = rh; }
            }
            if (dumped && dumped_n < 65536) {
                u32 k = 0;
                while (k < dumped_n && dumped[k] != hash) k++;
                if (k == dumped_n) {
                    dumped[dumped_n++] = hash;
                    snprintf(path, sizeof path, TEX_DIR "/dump/%08lx.bmp", (unsigned long)hash);
                    bmp_save(path, p->texels, p->tex_w, p->tex_h);
                }
            }
        }
        C3D_Tex *t = &texc[at].tex;
        if (!C3D_TexInit(t, w, h, GPU_RGBA8)) { free(repl); return 0; }
        /* tuiles de 8x8 en ordre de Morton */
        u32 *dst = t->data;
        for (int y = 0; y < h; y++) {
            int ty = y; /* ligne 0 de l image en tete de memoire, ou la GPU met t = 0 : t = 1 - t_DS / h */
            for (int x = 0; x < w; x++)
                dst[((ty >> 3) * (w >> 3) + (x >> 3)) * 64 + morton8(x & 7, ty & 7)] = __builtin_bswap32(src[y * w + x]);
        }
        free(repl);
        C3D_TexFlush(t);
        u32 rs = (p->tex >> 16) & 1, rt = (p->tex >> 17) & 1, fs = (p->tex >> 18) & 1, ft = (p->tex >> 19) & 1;
        C3D_TexSetWrap(t, rs ? (fs ? GPU_MIRRORED_REPEAT : GPU_REPEAT) : GPU_CLAMP_TO_EDGE,
                       rt ? (ft ? GPU_MIRRORED_REPEAT : GPU_REPEAT) : GPU_CLAMP_TO_EDGE);
        C3D_TexSetFilter(t, sharp ? GPU_NEAREST : GPU_LINEAR, GPU_NEAREST);
        texc[at].pixels = p->texels;
        return t;
    }
    return 0;
}

static GxScene scene;

static void collect_poly(const GxPoly *p, void *arg) {
    if (n_vtx3 + (p->n - 2) * 3 > MAX_VTX3) return;
    u32 raw_alpha = (p->attr >> 16) & 31;
    if (raw_alpha == 0) return; /* fil de fer : pas encore */
    C3D_Tex *tex = p->texels ? gpu_texture(p, scene.tex_gen) : 0;
    u32 mode = (p->attr >> 4) & 3;
    u8 m = !tex ? 0 : mode == 1 ? 2 : 1; /* 0 couleur seule, 1 texture x couleur, 2 decalcomanie */
    u8 blend = p->translucent;
    u8 depth_write = !p->translucent || ((p->attr >> 11) & 1);
    u32 fmt = (p->tex >> 26) & 7;
    u8 alpha_tex = fmt == 1 || fmt == 6;
    Batch *b = n_batches ? &batches[n_batches - 1] : 0;
    if (!b || b->tex != tex || b->mode != m || b->blend != blend || b->depth_write != depth_write || b->alpha_tex != alpha_tex) {
        if (n_batches >= NDS_MAX_POLYS) return;
        b = &batches[n_batches++];
        b->start = n_vtx3;
        b->count = 0;
        b->tex = tex;
        b->mode = m;
        b->blend = blend;
        b->depth_write = depth_write;
        b->alpha_tex = alpha_tex;
    }
    float a = raw_alpha / 31.0f;
    float iw = 1.0f / p->tex_w, ih = 1.0f / p->tex_h;
    for (int i = 1; i + 1 < p->n; i++) {
        const GxVertex *tri[3] = {&p->v[0], &p->v[i], &p->v[i + 1]};
        for (int k = 0; k < 3; k++) {
            const GxVertex *v = tri[k];
            Vtx3 *o = &vtx3[n_vtx3++];
            o->x = v->x; o->y = v->y; o->z = v->z; o->w = v->w;
            o->r = v->r / 31.0f; o->g = v->g / 31.0f; o->b = v->b / 31.0f; o->a = a;
            o->s = v->s * iw; o->t = 1.0f - v->t * ih;
        }
    }
    b->count += (p->n - 2) * 3;
    for (int i = 0; i < p->n; i++) {
        float w = p->v[i].w < 0 ? -p->v[i].w : p->v[i].w;
        scene_w_sum += w;
        scene_w_n++;
    }
}

/* fenetre 3D du DS -> pixels de l'ecran (ox, 0, a l'echelle sc) -> decoupage de la 3DS ; profondeur DS [-1, 1] -> [0, 1] */
static void scene_matrix(C3D_Mtx *out, const C3D_Mtx *proj, float ox, float sc) {
    float vw = (float)(scene.vx2 - scene.vx1 + 1), vh = (float)(scene.vy2 - scene.vy1 + 1);
    C3D_Mtx s;
    Mtx_Zeros(&s);
    s.r[0].x = vw * sc * 0.5f;
    s.r[0].w = ox + (scene.vx1 + vw * 0.5f) * sc;
    s.r[1].y = -vh * sc * 0.5f;
    s.r[1].w = ((192 - scene.vy1) - vh * 0.5f) * sc;
    s.r[2].z = 0.5f;
    s.r[2].w = 0.5f;
    s.r[3].w = 1.0f;
    Mtx_Multiply(out, proj, &s);
}

static void env_texture(void) {
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, 0, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
}

static void env_constant(u32 abgr) {
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_CONSTANT, 0, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
    C3D_TexEnvColor(env, abgr);
}

static void bind2d(const C3D_Mtx *proj) {
    C3D_BindProgram(&shader);
    C3D_AttrInfo *attr = C3D_GetAttrInfo();
    AttrInfo_Init(attr);
    AttrInfo_AddLoader(attr, 0, GPU_FLOAT, 3);
    AttrInfo_AddLoader(attr, 1, GPU_FLOAT, 2);
    C3D_BufInfo *buf = C3D_GetBufInfo();
    BufInfo_Init(buf);
    BufInfo_Add(buf, quad, sizeof(QuadVtx), 2, 0x10);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, u_projection, proj);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
}

/* la scene du DS sur l'ecran courant ; eye : -1 gauche, 0 sans relief, 1 droite */
static void draw_scene(const C3D_Mtx *proj, float ox, float sc, float eye) {
    if (!n_batches) return;
    C3D_Mtx mvp;
    scene_matrix(&mvp, proj, ox, sc);
    C3D_BindProgram(&shader3d);
    C3D_AttrInfo *attr = C3D_GetAttrInfo();
    AttrInfo_Init(attr);
    AttrInfo_AddLoader(attr, 0, GPU_FLOAT, 4);
    AttrInfo_AddLoader(attr, 1, GPU_FLOAT, 4);
    AttrInfo_AddLoader(attr, 2, GPU_FLOAT, 2);
    C3D_BufInfo *buf = C3D_GetBufInfo();
    BufInfo_Init(buf);
    BufInfo_Add(buf, vtx3, sizeof(Vtx3), 3, 0x210);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, u_mvp, &mvp);
    /* relief : decalage nul a la profondeur moyenne de la scene, devant elle vers l'interieur, au fond vers l'exterieur */
    float conv = scene_w_n ? scene_w_sum / scene_w_n : 1.0f;
    float e = eye * osGet3DSliderState() * 0.04f;
    C3D_FVUnifSet(GPU_VERTEX_SHADER, u_stereo, e, -e * conv, 0.0f, 0.0f);
    u32 aref = (scene.disp3d & 4) ? scene.aref * 255 / 31 : 0;
    for (int i = 0; i < n_batches; i++) {
        const Batch *b = &batches[i];
        C3D_TexEnv *env = C3D_GetTexEnv(0);
        C3D_TexEnvInit(env);
        if (b->mode == 0) {
            C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
            C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
        } else if (b->mode == 1) {
            C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
            C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
        } else {
            /* decalcomanie : couleur = texture sur la couleur du sommet selon l'alpha de la texture */
            C3D_TexEnvSrc(env, C3D_RGB, GPU_TEXTURE0, GPU_PRIMARY_COLOR, GPU_TEXTURE0);
            C3D_TexEnvOpRgb(env, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_ALPHA);
            C3D_TexEnvFunc(env, C3D_RGB, GPU_INTERPOLATE);
            C3D_TexEnvSrc(env, C3D_Alpha, GPU_PRIMARY_COLOR, 0, 0);
            C3D_TexEnvFunc(env, C3D_Alpha, GPU_REPLACE);
        }
        if (b->tex) C3D_TexBind(0, b->tex);
        /* texels a trous (formats sans alpha) : nets, comme gx_render (moins de la moitie : transparent) */
        u32 ref = b->tex && !b->alpha_tex ? 127 : aref;
        C3D_AlphaTest(true, GPU_GREATER, ref);
        if (b->blend) C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA);
        else C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
        C3D_DepthTest(true, GPU_GREATER, b->depth_write ? GPU_WRITE_ALL : GPU_WRITE_COLOR);
        C3D_DrawArrays(GPU_TRIANGLES, b->start, b->count);
    }
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA);
}

static void gpu_init(void) {
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE * 4);
    target_top = C3D_RenderTargetCreate(SCREEN_H, TOP_W, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    target_right = C3D_RenderTargetCreate(SCREEN_H, TOP_W, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    target_bottom = C3D_RenderTargetCreate(SCREEN_H, BOTTOM_W, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    C3D_RenderTargetSetOutput(target_top, GFX_TOP, GFX_LEFT, DISPLAY_FLAGS);
    C3D_RenderTargetSetOutput(target_right, GFX_TOP, GFX_RIGHT, DISPLAY_FLAGS);
    C3D_RenderTargetSetOutput(target_bottom, GFX_BOTTOM, GFX_LEFT, DISPLAY_FLAGS);

    shader_dvlb = DVLB_ParseFile((ctru_u32 *)present_3ds_v, sizeof present_3ds_v);
    shaderProgramInit(&shader);
    shaderProgramSetVsh(&shader, &shader_dvlb->DVLE[0]);
    u_projection = shaderInstanceGetUniformLocation(shader.vertexShader, "projection");
    shader3d_dvlb = DVLB_ParseFile((ctru_u32 *)present_3ds_3d_v, sizeof present_3ds_3d_v);
    shaderProgramInit(&shader3d);
    shaderProgramSetVsh(&shader3d, &shader3d_dvlb->DVLE[0]);
    u_mvp = shaderInstanceGetUniformLocation(shader3d.vertexShader, "mvp");
    u_stereo = shaderInstanceGetUniformLocation(shader3d.vertexShader, "stereo");

    /* 0,0 en haut a gauche, en pixels de l'ecran (Tilt : les ecrans de la 3DS sont tournes) */
    Mtx_OrthoTilt(&proj_top, 0.0f, TOP_W, SCREEN_H, 0.0f, 0.0f, 1.0f, true);
    Mtx_OrthoTilt(&proj_bottom, 0.0f, BOTTOM_W, SCREEN_H, 0.0f, 0.0f, 1.0f, true);

    quad = linearAlloc(sizeof(QuadVtx) * 8);
    set_quad(quad, (TOP_W - 320) / 2.0f, 0.0f, (TOP_W + 320) / 2.0f, SCREEN_H);
    set_quad(quad + 4, 0.0f, 0.0f, BOTTOM_W, SCREEN_H);
    GSPGPU_FlushDataCache(quad, sizeof(QuadVtx) * 8);
    vtx3 = linearAlloc(sizeof(Vtx3) * MAX_VTX3);

    int tw = 256 * pre;
    nds_log("memoire lineaire libre : %u Ko, VRAM libre : %u Ko", (u32)linearSpaceFree() / 1024, (u32)vramSpaceFree() / 1024);
    upload = linearAlloc(tw * tw * 4);
    nds_zero(upload, tw * tw * 4);
    for (int i = 0; i < 2; i++) {
        GPU_TEXTURE_FILTER_PARAM f = sharp ? GPU_NEAREST : GPU_LINEAR;
        C3D_TexInit(&tex_screen[i], tw, tw, GPU_RGBA8);
        C3D_TexSetFilter(&tex_screen[i], f, f);
        C3D_TexSetWrap(&tex_screen[i], GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
        C3D_TexInit(&tex_back[i], tw, tw, GPU_RGBA8);
        C3D_TexSetFilter(&tex_back[i], f, f);
        C3D_TexSetWrap(&tex_back[i], GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
    }
    C3D_CullFace(GPU_CULL_NONE);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA);
}

/* une image de gfx.c (octets R, G, B, A) dans la texture : RGBA8 de la GPU veut A, B, G, R, puis le passage en tuiles */
static void gpu_upload(C3D_Tex *tex, const u32 *src) {
    int tw = 256 * pre;
    for (int y = 0; y < PRESENT_H; y++) {
        const u32 *s = src + y * STRIDE;
        u32 *d = upload + y * pre * tw;
        if (pre == 1) {
            for (int x = 0; x < PRESENT_W; x++) d[x] = __builtin_bswap32(s[x]);
        } else {
            u32 *d2 = d + tw;
            for (int x = 0; x < PRESENT_W; x++) {
                u32 v = __builtin_bswap32(s[x]);
                d[2 * x] = d[2 * x + 1] = d2[2 * x] = d2[2 * x + 1] = v;
            }
        }
    }
    GSPGPU_FlushDataCache(upload, tw * PRESENT_H * pre * 4);
    C3D_SyncDisplayTransfer((ctru_u32 *)upload, GX_BUFFER_DIM(tw, tw), tex->data, GX_BUFFER_DIM(tw, tw), TEXTURE_FLAGS);
}

/* --dumpfb n : ce que montrent vraiment les ecrans de la 3DS (sortie de la GPU), toutes les n images dessinees, en BMP
 * 800x480 (haut : oeil gauche, oeil droit ; bas) : fb_XXXXXX.bmp. Lit le tampon que libctru va redonner, donc une image d'avance. */
static u32 dumpfb_every;
static int prof_gfx;

static void dump_fb(u32 frame) {
    enum { W = TOP_W * 2, H = SCREEN_H * 2 };
    static u8 file[54 + W * 3 * H];
    u8 *d = file;
    nds_zero(d, sizeof file);
    d[0] = 'B'; d[1] = 'M';
    *(u32 *)(d + 2) = sizeof file; *(u32 *)(d + 10) = 54; *(u32 *)(d + 14) = 40;
    *(u32 *)(d + 18) = W; *(u32 *)(d + 22) = H;
    *(u16 *)(d + 26) = 1; *(u16 *)(d + 28) = 24;
    /* oeil gauche, oeil droit (relief), puis l'ecran du bas */
    for (int s = 0; s < 3; s++) {
        int sw = s == 2 ? BOTTOM_W : TOP_W, ox = s == 2 ? (TOP_W - BOTTOM_W) / 2 : s * TOP_W, oy = s == 2 ? SCREEN_H : 0;
        if (s == 1 && !gfxIs3D()) continue;
        const u8 *fb = gfxGetFramebuffer(s == 2 ? GFX_BOTTOM : GFX_TOP, s == 1 ? GFX_RIGHT : GFX_LEFT, 0, 0); /* BGR8, colonnes de 240 de bas en haut */
        for (int y = 0; y < SCREEN_H; y++)
            for (int x = 0; x < sw; x++) {
                const u8 *p = fb + (x * SCREEN_H + (SCREEN_H - 1 - y)) * 3;
                int row = H - 1 - (oy + y); /* BMP : de bas en haut */
                u8 *o = d + 54 + (row * W + ox + x) * 3;
                o[0] = p[0]; o[1] = p[1]; o[2] = p[2];
            }
    }
    char name[32] = "fb_000000.bmp";
    for (int i = 8, v = (int)frame; i >= 3; i--, v /= 10) name[i] = (char)('0' + v % 10);
    os_file_save(name, file, sizeof file);
}

static inline u32 abgr15(u32 c, u32 a) {
    u32 r = (c & 31) * 255 / 31, g = ((c >> 5) & 31) * 255 / 31, b = ((c >> 10) & 31) * 255 / 31;
    return r | g << 8 | b << 16 | a << 24;
}

/* un ecran : 2D seule, ou dessous + fond de la 3D + 3D + dessus + luminosite */
static void draw_screen(int s, const C3D_Mtx *proj, int first_vtx, float ox, float eye) {
    int layered = screen_info[back_set][s].layered;
    bind2d(proj);
    if (layered) {
        env_texture();
        C3D_TexBind(0, &tex_back[s]);
        C3D_DrawArrays(GPU_TRIANGLE_STRIP, first_vtx, 4);
        /* fond de la 3D : couleur et alpha de CLEAR_COLOR la ou rien n'est dessine */
        u32 c = scene.clear, ca = ((c >> 16) & 31) * 255 / 31;
        if (ca) {
            env_constant(abgr15(c, ca));
            C3D_DrawArrays(GPU_TRIANGLE_STRIP, first_vtx, 4);
        }
        draw_scene(proj, ox, 1.25f, eye);
        bind2d(proj);
    }
    env_texture();
    C3D_TexBind(0, &tex_screen[s]);
    C3D_DrawArrays(GPU_TRIANGLE_STRIP, first_vtx, 4);
    u32 bm = screen_info[back_set][s].bright_mode, br = screen_info[back_set][s].bright;
    if (layered && (bm == 1 || bm == 2) && br) {
        env_constant((bm == 1 ? 0xFFFFFFu : 0) | (br * 255 / 16) << 24);
        C3D_DrawArrays(GPU_TRIANGLE_STRIP, first_vtx, 4);
    }
}

static void gpu_present(const u32 *top, const u32 *bottom) {
    static int ready;
    if (!ready) { gpu_init(); ready = 1; }
    if (dumpfb_every && flips % dumpfb_every == dumpfb_every - 1) dump_fb(flips);
    /* back_set : l'image que gfx.c vient de faire (present_flip le change apres) */
    int any_layered = screen_info[back_set][0].layered || screen_info[back_set][1].layered;
    u64 q0 = svcGetSystemTick();
    n_vtx3 = n_batches = 0;
    scene_w_sum = 0;
    scene_w_n = 0;
    if (any_layered) {
        gx_scene(&scene, collect_poly, 0);
        if (dumpfb_every && flips % dumpfb_every == 0) {
            /* --dumpfb : la meme liste dessinee aussi par la CPU (gx_render), cpu3d_XXXXXX.bmp, pour comparer avec la GPU */
            const u32 *c = gx_render(256, 192, 1, 0);
            static u8 file[54 + 256 * 3 * 192];
            u8 *d = file;
            nds_zero(d, 54);
            d[0] = 'B'; d[1] = 'M';
            *(u32 *)(d + 2) = sizeof file; *(u32 *)(d + 10) = 54; *(u32 *)(d + 14) = 40;
            *(u32 *)(d + 18) = 256; *(u32 *)(d + 22) = 192;
            *(u16 *)(d + 26) = 1; *(u16 *)(d + 28) = 24;
            for (int y = 0; y < 192; y++)
                for (int x = 0; x < 256; x++) {
                    u32 v = c[(191 - y) * 256 + x];
                    u8 *o = d + 54 + (y * 256 + x) * 3;
                    o[0] = (u8)(v >> 16); o[1] = (u8)(v >> 8); o[2] = (u8)v;
                }
            char name[32] = "cpu3d_000000.bmp";
            for (int i = 11, v = (int)flips; i >= 6; i--, v /= 10) name[i] = (char)('0' + v % 10);
            os_file_save(name, file, sizeof file);
        }
        GSPGPU_FlushDataCache(vtx3, sizeof(Vtx3) * (n_vtx3 ? n_vtx3 : 1));
    }
    u64 q1 = svcGetSystemTick();
    for (int s = 0; s < 2; s++) {
        if (screen_info[back_set][s].keep) continue;
        gpu_upload(&tex_screen[s], s ? bottom : top);
        if (screen_info[back_set][s].layered) gpu_upload(&tex_back[s], layers_back[back_set][s]);
    }
    static int stereo_on = -1;
    int stereo = osGet3DSliderState() > 0.0f && screen_info[back_set][0].layered;
    if (stereo != stereo_on) { gfxSet3D(stereo); stereo_on = stereo; } /* sans relief, un seul oeil */
    u64 q2 = svcGetSystemTick();
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    u64 q3 = svcGetSystemTick();
    C3D_RenderTargetClear(target_top, C3D_CLEAR_ALL, 0x000000FF, 0);
    C3D_RenderTargetClear(target_bottom, C3D_CLEAR_ALL, 0x000000FF, 0);
    C3D_FrameDrawOn(target_top);
    draw_screen(0, &proj_top, 0, (TOP_W - 320) / 2.0f, stereo ? -1.0f : 0.0f);
    if (stereo) {
        C3D_RenderTargetClear(target_right, C3D_CLEAR_ALL, 0x000000FF, 0);
        C3D_FrameDrawOn(target_right);
        draw_screen(0, &proj_top, 0, (TOP_W - 320) / 2.0f, 1.0f);
    }
    C3D_FrameDrawOn(target_bottom);
    draw_screen(1, &proj_bottom, 4, 0.0f, 0.0f);
    C3D_FrameEnd(0);
    if (prof_gfx) {
        static u64 acc[4];
        static u32 n, polys;
        u64 q4 = svcGetSystemTick();
        acc[0] += q1 - q0; acc[1] += q2 - q1; acc[2] += q3 - q2; acc[3] += q4 - q3;
        polys += n_vtx3 / 3;
        if (++n == 100) {
            u64 f = SYSCLOCK_ARM11 / 10000 * n;
            nds_log("prof gpu : scene %d, envoi %d, attente %d, dessin %d (1/10 ms), %u triangles/image", (int)(acc[0] / f),
                    (int)(acc[1] / f), (int)(acc[2] / f), (int)(acc[3] / f), polys / n);
            struct mallinfo mi = mallinfo();
            nds_log("prof memoire : newlib %u Ko pris (pic %u Ko), lineaire libre %u Ko, appli libre %u Ko sur %u Ko",
                    (u32)mi.uordblks / 1024, (u32)mi.arena / 1024, (u32)linearSpaceFree() / 1024,
                    (u32)osGetMemRegionFree(MEMREGION_APPLICATION) / 1024, (u32)osGetMemRegionSize(MEMREGION_APPLICATION) / 1024);
            n = polys = 0; acc[0] = acc[1] = acc[2] = acc[3] = 0;
        }
    }
}

void present_init(void) {
    const char *v;
    prof_gfx = nds_arg("--profgfx", 0);
    use_cpu = nds_arg("--cpu", 0);
    sharp = nds_arg("--sharp", 0);
    if (sharp || nds_arg("--smooth", 0)) pre = 1;
    dumptex = nds_arg("--dumptex", 0);
    if (!use_cpu && !use_cpu3d) pack_init();
    use_cpu3d = nds_arg("--cpu3d", 0);
    gfxInitDefault();
    { extern int os_3ds_gfx_up; os_3ds_gfx_up = 1; }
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
    if (nds_arg("--autotouch", &v) && v)
        while (*v && touch_n < 32) {
            u32 f = 0, x = 0, y = 0;
            while (*v >= '0' && *v <= '9') f = f * 10 + *v++ - '0';
            if (*v == ':') v++;
            while (*v >= '0' && *v <= '9') x = x * 10 + *v++ - '0';
            if (*v == ':') v++;
            while (*v >= '0' && *v <= '9') y = y * 10 + *v++ - '0';
            if (*v == ',') v++;
            touch_at[touch_n] = f;
            touch_px[touch_n] = x;
            touch_py[touch_n++] = y;
        }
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
    for (u32 i = 0; i < touch_n; i++)
        if (nds_frame - touch_at[i] < 6) { touch_down = 1; touch_x = (int)touch_px[i]; touch_y = (int)touch_py[i]; }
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
