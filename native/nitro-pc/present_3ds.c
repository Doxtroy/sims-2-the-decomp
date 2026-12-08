/* Sortie et entrees sur Nintendo 3DS, a la place de present.c (pas de launcher ni de memoire partagee) :
 * les deux ecrans DS au centre des ecrans de la 3DS (256x192 dans 400x240 en haut, dans 320x240 en bas), les boutons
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

void present_init(void) {
    const char *v;
    gfxInitDefault();
    gfxSetScreenFormat(GFX_TOP, GSP_RGBA8_OES);
    gfxSetScreenFormat(GFX_BOTTOM, GSP_RGBA8_OES);
    gfxSetDoubleBuffering(GFX_TOP, true);
    gfxSetDoubleBuffering(GFX_BOTTOM, true);
    if (nds_arg("--lang", &v) && v) lang_fr = v[0] == 'f';
    if (nds_arg("--frames", &v) && v) { while (*v) max_frames = max_frames * 10 + *v++ - '0'; }
    if (nds_arg("--dump", &v) && v) { while (*v) dump_every = dump_every * 10 + *v++ - '0'; }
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
    blit(GFX_TOP, TOP_W, frames[back_set][0]);
    blit(GFX_BOTTOM, BOTTOM_W, frames[back_set][1]);
    gfxFlushBuffers();
    gfxSwapBuffers();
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
        int x = (int)t.px - (BOTTOM_W - PRESENT_W) / 2, y = (int)t.py - (SCREEN_H - PRESENT_H) / 2;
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
