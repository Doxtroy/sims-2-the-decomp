/* nitro-pc : runtime natif des jeux DS decompiles. Le code du jeu tourne en natif, la memoire DS est dans une fenetre (DS()). */
#ifndef NITRO_H
#define NITRO_H

typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
typedef long long s64;
typedef __UINTPTR_TYPE__ uptr; /* entier de la taille d'un pointeur de l'hote */

/* Memoire DS : l'adresse DS a vit a nds_mem + a, dans une fenetre de 4 Go reservee au demarrage (native/MACOS.md 3.1).
 * Windows 32 bits : nds_mem est la constante 0, la memoire est aux adresses DS et DS()/HOST2DS() ne coutent rien.
 * DS(a) : adresse DS -> pointeur de l'hote. HOST2DS(p) : pointeur de l'hote dans la fenetre -> adresse DS.
 * Meme definitions dans le PRELUDE de tools/arm2c.py. */
#if defined(__3DS__) && !defined(NDS_MEM_BASE)
#define NDS_MEM_BASE 0x07810000u /* adresse DS 0x01FF0000 -> 0x09800000, apres le tas de newlib (os_3ds.c) */
#endif
#if defined(_WIN32) && defined(__i386__)
#define NDS_IDENTITY 1
#define nds_mem ((uptr)0)
#elif defined(NDS_MEM_BASE)
/* Hote 32 bits sans fenetre de 4 Go ni adresses DS libres (3DS) : decalage constant, la memoire DS jusqu'a l'OAM seulement.
 * Le slot GBA n'est pas reserve (NDS_IS_GBA : lu vide par nds_io_read) et les piles vont entre l'OAM et le slot GBA. */
#define NDS_IDENTITY 0
#define nds_mem ((uptr)NDS_MEM_BASE)
#define NDS_COMPACT 1
#define NDS_STACK_BASE 0x07100000u
#define NDS_MAIN_STACK (2u << 20)
#else
#define NDS_IDENTITY 0
extern uptr nds_mem;
#endif
#ifndef NDS_COMPACT
#define NDS_COMPACT 0
#define NDS_STACK_BASE 0x20000000u /* adresse DS des piles, apres tout ce que le DS adresse */
#define NDS_MAIN_STACK (16u << 20)
#endif
/* Tailles des tampons du rendu : une machine a peu de memoire (NDS_COMPACT) se limite a la definition x2 et aux
 * 2048 polygones du DS ; un PC garde de la marge (x6 en 16:9 : 2688 x 1152, listes de 8192). */
#if NDS_COMPACT
#define NDS_FRAME_W 512
#define NDS_FRAME_H 384
#define NDS_MAX_POLYS 2048
#define NDS_TEX_ARENA_MB 8
#define NDS_MAX_FINE 2
#else
#define NDS_FRAME_W 2688
#define NDS_FRAME_H 1152
#define NDS_MAX_POLYS 8192
#define NDS_TEX_ARENA_MB 40
#define NDS_MAX_FINE 4
#endif
/* slot GBA (ROM et SRAM) : hors de la memoire de l'hote en NDS_COMPACT */
#define NDS_IS_GBA(a) (NDS_COMPACT && (u32)(a) - 0x08000000u < 0x02010000u)
#define DS(a) ((u8 *)(nds_mem + (u32)(a)))
#if defined(NDS_INSTRUMENT) && !NDS_IDENTITY
u32 nds_host2ds(const volatile void *p); /* verifie que p est dans la fenetre */
#define HOST2DS(p) nds_host2ds(p)
#else
#define HOST2DS(p) ((u32)((uptr)(p) - nds_mem))
#endif

/* Donnees du jeu que le runtime nomme. Windows 32 bits : symbole absolu a l'adresse DS (dsabs.s de native_build.py).
 * Ailleurs (ld64 n'a pas de symboles absolus utilisables) : le build fournit nds_addr_<nom>, voir MACOS.md 3.6. */
/* Fonctions du jeu que le runtime appelle par leur nom : hors Windows 32 bits, native_build.py prefixe ds_ toutes les
 * fonctions du jeu, pour que memcpy, exit, sprintf... du jeu (qui prennent des adresses DS) ne remplacent pas ceux de
 * libSystem dans les appels du runtime et ceux que clang ajoute de lui-meme. */
#if NDS_IDENTITY
#define GAME_SYM(name) extern char name[]
#define GAME_ADDR(name) ((u32)(uptr)(name))
#define GAME_FN(name) name
#else
#define GAME_SYM(name) extern const u32 nds_addr_##name
#define GAME_ADDR(name) (nds_addr_##name)
#define GAME_FN(name) ds_##name
#endif

/* registres et memoire DS a une adresse DS fixe */
#define REG32(a) (*(volatile u32 *)DS(a))
#define REG16(a) (*(volatile u16 *)DS(a))
#define REG8(a) (*(volatile u8 *)DS(a))
#define IO 0x04000000u

/* plateforme : memoire, fichiers, fils, temps, son (os_win32.c ; macOS : os_posix.c, audio_coreaudio.c ; 3DS : os_3ds.c) */
#include "os.h"

/* core.c */
extern u32 nds_cpsr;
extern u8 *nds_rom;     /* toute la rom en memoire ; 0 en NDS_COMPACT : lue dans le fichier (nds_rom_read) */
extern u32 nds_rom_size;
void nds_rom_read(u32 pos, void *dst, u32 size);
extern u32 nds_frame;
void nds_log(const char *fmt, ...);
void nds_fatal(const char *fmt, ...);
u32 nds_dtcm_base(void);
extern u32 nds_sp, nds_lr; /* pile ARM et retour de la fonction du jeu appelee, code traduit en NDS_EH seulement */
void nds_copy(void *dst, const void *src, u32 n);
void nds_zero(void *dst, u32 n);
int nds_arg(const char *name, const char **value);
/* mods.c : mods natifs (native/sdk/nds_mod.h). Une liste vide = rien a appeler, un seul test dans le runtime. */
void nds_mods_load(void);
void nds_mods_crash_note(void);
const char *nds_mods_fingerprint(void);
typedef struct { void *frame, *gx, *polygon, *present, *audio, *io_read, *io_write, *irq, *rom_read; } NdsCallbacks;
extern NdsCallbacks nds_cb;
extern int nds_mods_input_taken, nds_mods_mouse_captured;
void nds_mods_frame(u32 frame);
int nds_mods_gx(u32 cmd, u32 *params, u32 count);
int nds_mods_polygon(void *vertices, int n, u32 attr, u32 tex, u32 pal); /* nds_vertex de nds_mod.h */
void nds_mods_present(u32 *top, u32 *bottom, int w, int h, int stride);
void nds_mods_audio(s16 *stereo, u32 frames);
u32 nds_mods_io_read(u32 addr, u32 size, u32 value);
int nds_mods_io_write(u32 addr, u32 size, u32 *value);
void nds_mods_irq(u32 bits);
void nds_mods_rom_read(u32 pos, u32 size, u8 *dst);
/* calltab.c : accroches des fonctions */
int nds_hook_install(u32 addr, void *fn, void **original);
int nds_hook_peek(u32 addr, void **current);
void *nds_hook_body(u32 addr);
uptr nds_call_target_or_0(u32 a);
extern int nds_fixed_clock; /* --fixed-clock (io.c) : images reproductibles */
void snd_fixed_frame(void);
/* context.c : fils verts (OS_SaveContext/OS_LoadContext) et piles de l'hote */
extern uptr nds_last_load_sp;
void nds_ctx_init(u32 ctx, u8 *stack, u32 size, void (*entry)(u32), u32 func); /* 1er OS_LoadContext(ctx) : entry(ctx) */
u32 nds_ctx_func(u32 ctx);
void nds_run_on_stack(u8 *top, void (*fn)(void)); /* top aligne sur 16 ; fn ne revient pas */
void nds_dump_threads(void);
/* calltab.c : adresse DS d'une fonction du jeu (bit Thumb compris) -> fonction de l'hote ; fatal si inconnue */
void nds_code_map_init(void);
uptr nds_call_target(u32 a);

/* io.c */
void io_init(void);
void io_before_read(u32 addr);
void io_after_write(u32 addr);
int io_irq_ready(void);
void io_poll(void);
void io_wait_irq(void);
void io_raise(u32 bits);
u32 io_cycles(void);
void irq_deliver(void);
void dma_vblank(void);

/* gx3d.c */
void gx_write(u32 reg, u32 value);
void gx_fifo_word(u32 value);
void gx_begin_frame(void);
u32 gx_status(void);
const u32 *gx_render(int w, int h, int k, int margin);
/* La liste 3D pour un dessin par la GPU de la machine (3DS) au lieu de gx_render : sommets en coordonnees de decoupage
 * du DS (x, y, z, w), couleur 0-31, texture en texels. Polygones opaques puis translucides, deja decoupes. */
typedef struct { float x, y, z, w, r, g, b, s, t; } GxVertex;
typedef struct {
    GxVertex v[10];
    int n;
    u32 attr, tex, pal;  /* registres POLYGON_ATTR, TEXIMAGE_PARAM, PLTT_BASE */
    int translucent;
    const u32 *texels;   /* RGBA 8 bits (octets R, G, B, A), 0 sans texture ; meme pointeur = meme image tant que tex_gen ne bouge pas */
    int tex_w, tex_h;
} GxPoly;
typedef struct {
    u32 disp3d, clear, cdepth, aref, flags; /* DISP3DCNT, CLEAR_COLOR, CLEAR_DEPTH, ALPHA_TEST_REF, SWAP_BUFFERS */
    u16 toon[32];
    int vx1, vy1, vx2, vy2;                 /* fenetre (viewport) */
    u32 tex_gen;                            /* change quand les images des textures sont refaites */
    int n;
} GxScene;
int gx_scene(GxScene *sc, void (*fn)(const GxPoly *p, void *arg), void *arg);

/* gfx.c */
int gfx_idle(void);    /* le jeu attend une interruption : une etape de la copie du VBlank ; 1 s'il en reste */
void gfx_resume(void); /* le jeu reprend : cette copie ne vaut plus */
void gfx_render(void);
void vram_cnt_changed(void);
u8 *vram_bank(int index);
u8 *vram_tex_slot(int slot);
u8 *vram_texpal_slot(int slot);
void gfx_parallel(void (*fn)(void *arg, int band, int bands), void *arg);

/* present.c */
void present_init(void);
void present_frame(void);
u32 present_keys(void);
u32 present_pad(void);
void present_notice(const char *text, u32 ms);
void present_input_extra(u32 *buttons, int *wheel, u32 *keys);
const char *present_language(void);
void io_set_speed(u32 pct);
void snd_set_volume(u32 pct);
u32 present_window_flags(void);
void present_flags_changed(void);
void present_touch(int *down, int *x, int *y);
void present_mouse(int *x, int *y);
void present_config(int *scale, int *ds_width);
void present_back(u32 **top, u32 **bottom);
void present_flip(int w, int h, u32 frame);
/* 3D par la GPU de la machine : gfx.c ne dessine pas la 3D (gx_render) ; pour l'ecran qui la montre il donne deux images,
 * le dessous (ce que la 3D laisse voir) et le dessus avec alpha (2D devant la 3D), sans la luminosite generale. */
int present_gpu3d(void);
void present_back_layers(u32 **top, u32 **bottom);
void present_screen_info(int bottom, int layered, u32 bright_mode, u32 bright);
/* L'ecran n'a pas change depuis l'image precedente : 1 si la presentation garde ce qu'elle a deja (rien a composer) */
int present_screen_keep(int bottom);

/* arm7.c */
void arm7_fifo_send(u32 word);
void arm7_init(void);
void arm7_tick(void);
void snd_start_output(void);

#endif
