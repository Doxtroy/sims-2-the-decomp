/* Couche systeme pour la Nintendo 3DS (devkitARM + libctru) : tous les appels systeme du runtime sont ici.
 * Memoire DS a decalage constant (NDS_MEM_BASE de nitro.h, NDS_COMPACT) : pas de fenetre de 4 Go sur un ARM11 32 bits ;
 * les zones de nds_start et les piles sont engagees a leur adresse fixe dans la zone du tas de l'application.
 * Pas de mods natifs (pas de bibliotheques partagees), pas de reseau, pas de launcher (ni stdin, ni memoire partagee),
 * pas de piege des registres (--with-c) : mode traduit seulement.
 * libctru nomme ses types comme nitro.h (u32 = unsigned long chez elle) : ses en-tetes passent avant, sous d'autres noms. */
#if !defined(__3DS__)
#error "os_3ds.c : Nintendo 3DS seulement (devkitARM, -D__3DS__)"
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
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#undef u8
#undef u16
#undef u32
#undef u64
#undef s8
#undef s16
#undef s32
#undef s64

#include "nitro.h"
#include "os.h"

_Static_assert(sizeof(void *) == 4, "os_3ds.c : 32 bits");

/* Dossier du jeu sur la carte SD : la rom, les sauvegardes, le journal, args.txt (une option par ligne). */
#ifndef OS_3DS_DIR
#define OS_3DS_DIR "sdmc:/3ds/sims2"
#endif

/* ------------------------------------------------------------------ tas de libctru */
/* La zone du tas de l'application ne va que de 0x08000000 a 0x0E000000 (96 Mo ; au-dela la vraie console refuse
 * svcControlMemory, Azahar non) et la memoire DS a decalage constant en prend 0x01FF0000..0x07800000 (piles comprises).
 * libctru y met d'habitude le tas de newlib : on le met en memoire lineaire, avec la memoire lineaire de la GPU et du son,
 * et la zone du tas reste entiere pour la memoire DS (NDS_MEM_BASE + 0x01FF0000 = 0x08000000). */
#define NEWLIB_HEAP (24u << 20)
#define LINEAR_HEAP (32u << 20)
_Static_assert(NDS_MEM_BASE + 0x01FF0000u >= 0x08000000u, "memoire DS sous la zone du tas");
_Static_assert(NDS_MEM_BASE + 0x07800000u <= 0x0E000000u, "piles DS hors de la zone du tas");
extern char *fake_heap_start, *fake_heap_end;
extern ctru_u32 __ctru_heap, __ctru_heap_size, __ctru_linear_heap, __ctru_linear_heap_size;
void __system_allocateHeaps(void) {
    ctru_u32 heap = 0, linear = 0;
    if (R_FAILED(svcControlMemory(&heap, 0, 0, NEWLIB_HEAP, MEMOP_ALLOC_LINEAR, MEMPERM_READ | MEMPERM_WRITE)))
        svcBreak(USERBREAK_PANIC);
    if (R_FAILED(svcControlMemory(&linear, 0, 0, LINEAR_HEAP, MEMOP_ALLOC_LINEAR, MEMPERM_READ | MEMPERM_WRITE)))
        svcBreak(USERBREAK_PANIC);
    __ctru_heap = heap;
    __ctru_heap_size = NEWLIB_HEAP;
    __ctru_linear_heap = linear;
    __ctru_linear_heap_size = LINEAR_HEAP;
    mappableInit(OS_MAP_AREA_BEGIN, OS_MAP_AREA_END);
    fake_heap_start = (char *)heap;
    fake_heap_end = fake_heap_start + NEWLIB_HEAP;
}

/* ------------------------------------------------------------------ point d'entree */
#ifndef OS_NO_MAIN
void nds_start(void);
static int g_argc;
static int os_3ds_core1 = 1; /* --core0 : tous les fils sur le coeur de l application */
static const char *g_argv[32];

static void read_args(int argc, char **argv) {
    static char text[2048], rom[256];
    g_argv[g_argc++] = argc > 0 && argv[0] ? argv[0] : "sims2.3dsx";
    snprintf(rom, sizeof rom, "%s/rom.nds", OS_3DS_DIR);
    g_argv[g_argc++] = rom;
    char path[256];
    snprintf(path, sizeof path, "%s/args.txt", OS_3DS_DIR);
    FILE *f = fopen(path, "rb");
    if (!f) return;
    size_t n = fread(text, 1, sizeof text - 1, f);
    fclose(f);
    text[n] = 0;
    for (char *p = text; *p && g_argc < 32;) {
        while (*p == '\r' || *p == '\n' || *p == ' ') *p++ = 0;
        if (!*p) break;
        g_argv[g_argc++] = p;
        while (*p && *p != '\r' && *p != '\n') p++;
    }
}

/* --watchdog (args.txt) : toutes les 3 s, l'image en cours et les dernieres fonctions entrees (version --instrument) */
static void watchdog(void *arg) {
#ifdef NDS_INSTRUMENT
    extern u32 nds_ring[4096], nds_ring_pos;
#else
    static u32 nds_ring[4096], nds_ring_pos; /* sans --instrument : seulement l'image en cours */
#endif
    for (;;) {
        svcSleepThread(3000000000LL);
        u32 p = nds_ring_pos;
        nds_log("vigile : image %u, appels %u : %x %x %x %x %x %x", nds_frame, p, nds_ring[(p - 6) & 4095],
                nds_ring[(p - 5) & 4095], nds_ring[(p - 4) & 4095], nds_ring[(p - 3) & 4095], nds_ring[(p - 2) & 4095],
                nds_ring[(p - 1) & 4095]);
    }
}

int main(int argc, char **argv) {
    osSetSpeedupEnable(true); /* New 3DS : 804 MHz et le cache L2 */
    APT_SetAppCpuTimeLimit(80); /* le coeur 1 pour le rendu et le son (os_thread_start) */
    read_args(argc, argv);
    for (int i = 1; i < g_argc; i++)
        if (!strcmp(g_argv[i], "--watchdog")) threadCreate(watchdog, 0, 0x4000, 0x18, -2, true);
        else if (!strcmp(g_argv[i], "--core0")) os_3ds_core1 = 0;
    nds_start();
    return 3;
}
#endif

/* ------------------------------------------------------------------ memoire */
#define PAGE 0x1000u

/* Comme MEM_COMMIT : les pages deja engagees gardent leur contenu, les autres sont engagees a zero. Hors de la zone
 * du tas (want = 0) : newlib, aligne sur la page. */
void *os_mem_alloc(void *want, u32 size) {
    if (!size) size = 1;
    if (!want) {
        void *p = memalign(PAGE, size);
        if (p) memset(p, 0, size);
        return p;
    }
    ctru_u32 a = (ctru_u32)(uptr)want & ~(PAGE - 1), end = ((ctru_u32)(uptr)want + size + PAGE - 1) & ~(PAGE - 1);
    while (a < end) {
        MemInfo mi;
        PageInfo pi;
        if (R_FAILED(svcQueryMemory(&mi, &pi, a))) return 0;
        ctru_u32 block_end = mi.base_addr + mi.size;
        if (block_end > end) block_end = end;
        if (mi.state == MEMSTATE_FREE) {
            ctru_u32 out;
            if (R_FAILED(svcControlMemory(&out, a, 0, block_end - a, MEMOP_ALLOC, MEMPERM_READ | MEMPERM_WRITE))) return 0;
            memset((void *)a, 0, block_end - a); /* le noyau ne promet pas des pages a zero */
        } else if (!(mi.perm & MEMPERM_WRITE)) {
            if (R_FAILED(svcControlMemory(&(ctru_u32){0}, a, 0, block_end - a, MEMOP_PROT, MEMPERM_READ | MEMPERM_WRITE))) return 0;
        }
        a = block_end;
    }
    return want;
}

void os_mem_protect(void *p, u32 size, int prot) {
    ctru_u32 a = (ctru_u32)(uptr)p & ~(PAGE - 1), end = ((ctru_u32)(uptr)p + size + PAGE - 1) & ~(PAGE - 1);
    ctru_u32 out;
    svcControlMemory(&out, a, 0, end - a, MEMOP_PROT, prot == OS_RW ? MEMPERM_READ | MEMPERM_WRITE : MEMPERM_DONTCARE);
}

/* ------------------------------------------------------------------ fichiers */
/* chemin relatif (sauvegardes, --dump) : dans le dossier du jeu */
static const char *sd_path(const char *path, char *buf, u32 max) {
    if (strchr(path, ':')) return path;
    snprintf(buf, max, "%s/%s", OS_3DS_DIR, path);
    return buf;
}

void *os_file_load(const char *path, u32 *size) {
    char buf[300];
    FILE *f = fopen(sd_path(path, buf, sizeof buf), "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    u8 *data = n > 0 ? os_mem_alloc(0, (u32)n) : 0;
    if (data) fread(data, 1, (size_t)n, f);
    fclose(f);
    if (!data) return 0;
    *size = (u32)n;
    return data;
}

u32 os_file_read(const char *path, void *buf, u32 max) {
    char pb[300];
    FILE *f = fopen(sd_path(path, pb, sizeof pb), "rb");
    if (!f) return (u32)-1;
    u32 got = (u32)fread(buf, 1, max, f);
    fclose(f);
    return got;
}

OsFile os_file_create(const char *path) {
    char buf[300];
    FILE *f = fopen(sd_path(path, buf, sizeof buf), "wb");
    return f ? (OsFile)f : OS_BAD_FILE;
}

int os_file_write(OsFile f, const void *data, u32 size) { return fwrite(data, 1, size, (FILE *)f) == size ? 0 : -1; }

void os_file_close(OsFile f) { fclose((FILE *)f); }

int os_file_save(const char *path, const void *data, u32 size) {
    OsFile f = os_file_create(path);
    if (f == OS_BAD_FILE) return -1;
    int r = os_file_write(f, data, size);
    os_file_close(f);
    return r;
}

/* rom : un seul fichier ouvert, lu sous verrou (fil du jeu, fil du son) */
static FILE *rom_file;
static LightLock rom_lock;

int os_rom_open(const char *path, u32 *size) {
    char buf[300];
    rom_file = fopen(sd_path(path, buf, sizeof buf), "rb");
    if (!rom_file) return 0;
    setvbuf(rom_file, 0, _IOFBF, 64 * 1024);
    LightLock_Init(&rom_lock);
    fseek(rom_file, 0, SEEK_END);
    *size = (u32)ftell(rom_file);
    return 1;
}

void os_rom_read(u32 pos, void *dst, u32 size) {
    LightLock_Lock(&rom_lock);
    fseek(rom_file, (long)pos, SEEK_SET);
    fread(dst, 1, size, rom_file);
    LightLock_Unlock(&rom_lock);
}

/* ------------------------------------------------------------------ processus */
/* une erreur fatale (rom absente, memoire...) s'affiche a l'ecran au lieu de rendre la main au menu sans rien dire */
int os_3ds_gfx_up; /* present_init a fait gfxInitDefault */
static char last_line[256];
void os_exit(u32 code) {
    if (code && !os_3ds_gfx_up) {
        gfxInitDefault();
        consoleInit(GFX_TOP, 0);
        printf("\n Los Sims 2 (port 3DS): error\n\n %s\n\n Carpeta del juego: %s/\n (rom.nds, args.txt, log.txt)\n\n"
               " Pulsa START para salir.\n", last_line, OS_3DS_DIR);
        while (aptMainLoop()) {
            hidScanInput();
            if (hidKeysDown() & KEY_START) break;
            gfxFlushBuffers();
            gfxSwapBuffers();
            gspWaitForVBlank();
        }
        gfxExit();
    } else if (code) {
        errorConf e;
        errorInit(&e, ERROR_TEXT_WORD_WRAP, CFG_LANGUAGE_EN);
        errorText(&e, last_line);
        errorDisp(&e);
    }
    exit((int)code);
}

/* journal : le debogueur (Luma, Citra/Azahar) et OS_3DS_DIR/log.txt */
void os_stderr_write(const void *buf, u32 size) {
    static FILE *log;
    static int tried;
    svcOutputDebugString(buf, (s32)size);
    {
        u32 n = size < sizeof last_line - 1 ? size : sizeof last_line - 1;
        const char *b = buf;
        while (n && (b[n - 1] == 10 || b[n - 1] == 13)) n--;
        if (n) { memcpy(last_line, b, n); last_line[n] = 0; }
    }
    if (!tried) {
        char path[256];
        tried = 1;
        mkdir("sdmc:/3ds", 0777);
        mkdir(OS_3DS_DIR, 0777);
        snprintf(path, sizeof path, "%s/log.txt", OS_3DS_DIR);
        log = fopen(path, "w");
    }
    if (log) {
        fwrite(buf, 1, size, log);
        fflush(log);
    }
}

u32 os_stdin_read(void *buf, u32 max) { return 0; } /* pas de launcher */

int os_get_args(const char **argv, int max) {
#ifndef OS_NO_MAIN
    int n = g_argc < max ? g_argc : max;
    for (int i = 0; i < n; i++) argv[i] = g_argv[i];
    return n;
#else
    return 0;
#endif
}

void *os_lib_open(const char *path) { return 0; } /* pas de mods natifs */
void *os_lib_sym(void *lib, const char *name) { return 0; }

/* ------------------------------------------------------------------ fils */
/* Fils de libctru : sur le coeur 1 quand il est accorde, sinon sur le coeur de l'application ; le son passe devant
 * (os_thread_set_high_priority). */
typedef struct { OsThreadFn fn; void *arg; } Start;

static void fault_here(void);
static void thread_entry(void *param) {
    fault_here();
    Start s = *(Start *)param;
    free(param);
    s.fn(s.arg);
}

int os_thread_start(OsThreadFn fn, void *arg, u32 stack_size) {
    Start *s = malloc(sizeof *s);
    if (!s) return 0;
    s->fn = fn;
    s->arg = arg;
    ctru_s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    /* coeur 1 (systeme, 80 % accordes dans main) : rendu et son a cote du jeu ; sinon celui de l'application */
    /* New 3DS : le coeur 2 aussi, en alternance (le premier fil, celui des calculs de gfx.c, y va) */
    static int started;
    bool n3ds = false;
    APT_CheckNew3DS(&n3ds);
    int core = !os_3ds_core1 ? -2 : n3ds && started++ % 2 == 0 ? 2 : 1;
    Thread t = threadCreate(thread_entry, s, stack_size ? stack_size : 0x10000, prio - 1, core, true);
    if (!t) t = threadCreate(thread_entry, s, stack_size ? stack_size : 0x10000, prio + 1, -2, true);
    if (!t) { free(s); return 0; }
    return 1;
}

void os_thread_set_high_priority(void) {
    ctru_s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    if (prio > 0x19) svcSetThreadPriority(CUR_THREAD_HANDLE, 0x19);
}

int os_cpu_count(void) { return 1; } /* un seul coeur sans limite de temps pour l'application */

void os_sleep(u32 ms) { svcSleepThread((s64)ms * 1000000); }

void os_yield(void) { svcSleepThread(0); }

OsEvent os_event_create(void) {
    LightEvent *e = malloc(sizeof *e);
    if (e) LightEvent_Init(e, RESET_ONESHOT);
    return e;
}

void os_event_set(OsEvent e) { LightEvent_Signal(e); }
void os_event_wait(OsEvent e) { LightEvent_Wait(e); }

void os_stack_bounds(uptr *lo, uptr *hi) { *lo = *hi = 0; } /* sans objet hors de Windows */
void os_set_stack_bounds(uptr lo, uptr hi) {}

/* --prof : pas d'echantillonnage d'un autre fil */
void *os_thread_self(void) { return 0; }
int os_thread_sample(void *thread, uptr *ip, uptr *sp) { *ip = *sp = 0; return 0; }

/* ------------------------------------------------------------------ temps */
s64 os_time_freq(void) { return SYSCLOCK_ARM11; }
s64 os_time_now(void) { return (s64)svcGetSystemTick(); }
void os_time_hires(void) {}

void os_local_time(OsTime *t) {
    time_t now = time(0); /* heure locale de la console */
    struct tm *tm = gmtime(&now);
    t->year = (u32)tm->tm_year + 1900;
    t->month = (u32)tm->tm_mon + 1;
    t->dow = (u32)tm->tm_wday;
    t->day = (u32)tm->tm_mday;
    t->hour = (u32)tm->tm_hour;
    t->minute = (u32)tm->tm_min;
    t->second = (u32)tm->tm_sec;
}

/* ------------------------------------------------------------------ pas de launcher, pas de reseau */
void *os_shm_open(const char *name) { return 0; }

u32 os_tcp_listen(u32 port) { return OS_NO_SOCKET; }
u32 os_tcp_accept(u32 listener) { return OS_NO_SOCKET; }
u32 os_tcp_connect(const char *host, u32 port) { return OS_NO_SOCKET; }
void os_tcp_send(u32 s, const void *data, u32 size) {}
int os_tcp_recv(u32 s, void *buf, u32 max) { return 0; }
void os_tcp_close(u32 s) {}

/* ------------------------------------------------------------------ exceptions */
/* Mode traduit seulement : une faute d'acces va au journal par le gestionnaire de libctru (ecran d'erreur de Luma). */
static OsFaultFn fault_fn;
/* faute du processeur : registres et piles au journal, puis fin (pas de reprise en mode traduit) */
static void on_cpu_fault(ERRF_ExceptionInfo *e, CpuRegisters *r) {
    char msg[512];
    int n = snprintf(msg, sizeof msg, "faute %d far=%08lx fsr=%08lx pc=%08lx lr=%08lx sp=%08lx r0=%08lx r1=%08lx r2=%08lx r3=%08lx r4=%08lx r5=%08lx\n",
                     (int)e->type, (unsigned long)e->far, (unsigned long)e->fsr, (unsigned long)r->pc, (unsigned long)r->lr,
                     (unsigned long)r->sp, (unsigned long)r->r[0], (unsigned long)r->r[1], (unsigned long)r->r[2],
                     (unsigned long)r->r[3], (unsigned long)r->r[4], (unsigned long)r->r[5]);
    os_stderr_write(msg, (u32)n);
    const ctru_u32 *st = (const ctru_u32 *)r->sp;
    for (int i = 0; i < 64; i++)
        if (st[i] >= 0x00100000u && st[i] < 0x01000000u) { /* adresses de code de l'hote : la pile d'appels */
            n = snprintf(msg, sizeof msg, "  pile %08lx\n", (unsigned long)st[i]);
            os_stderr_write(msg, (u32)n);
        }
    svcExitProcess();
}
static void fault_here(void) { threadOnException(on_cpu_fault, RUN_HANDLER_ON_FAULTING_STACK, WRITE_DATA_TO_FAULTING_STACK); }
void os_fault_install(OsFaultFn fn) {
    fault_fn = fn;
    fault_here();
}
uptr os_fault_reg(const OsFault *f, int reg) { return 0; }

static void no_trap(void) {
    static const char msg[] = "piege des registres absent sur 3DS (--with-c)\n";
    os_stderr_write(msg, sizeof msg - 1);
    exit(5);
}
void os_fault_set_step(OsFault *f, int on) { if (on) no_trap(); }
void os_fault_call(OsFault *f, void (*fn)(void)) { no_trap(); }

/* ------------------------------------------------------------------ son (DSP, ndsp) */
/* Il faut sdmc:/3ds/dspfirm.cdc (DSP1 le copie depuis la console). Tampons en memoire lineaire, une seule voie stereo. */
enum { AUDIO_BUFS = 4 };
struct OsAudio {
    ndspWaveBuf buf[AUDIO_BUFS];
    s16 *data;
    u32 frames, next;
    LightEvent done;
};

static void audio_callback(void *arg) { LightEvent_Signal(&((OsAudio *)arg)->done); }

OsAudio *os_audio_open(u32 rate, u32 frames) {
    if (R_FAILED(ndspInit())) return 0;
    OsAudio *a = calloc(1, sizeof *a);
    if (!a) return 0;
    a->frames = frames;
    a->data = linearAlloc(frames * 4 * AUDIO_BUFS);
    if (!a->data) { free(a); ndspExit(); return 0; }
    memset(a->data, 0, frames * 4 * AUDIO_BUFS);
    LightEvent_Init(&a->done, RESET_ONESHOT);
    ndspSetOutputMode(NDSP_OUTPUT_STEREO);
    ndspChnReset(0);
    ndspChnSetInterp(0, NDSP_INTERP_LINEAR);
    ndspChnSetRate(0, (float)rate);
    ndspChnSetFormat(0, NDSP_FORMAT_STEREO_PCM16);
    float mix[12] = {1.0f, 1.0f};
    ndspChnSetMix(0, mix);
    for (int i = 0; i < AUDIO_BUFS; i++) {
        a->buf[i].data_vaddr = a->data + i * frames * 2;
        a->buf[i].nsamples = frames;
        a->buf[i].status = NDSP_WBUF_DONE;
    }
    ndspSetCallback(audio_callback, a);
    return a;
}

u32 os_audio_depth(OsAudio *a) { return AUDIO_BUFS; }

s16 *os_audio_acquire(OsAudio *a) {
    ndspWaveBuf *b = &a->buf[a->next];
    while (b->status != NDSP_WBUF_DONE && b->status != NDSP_WBUF_FREE) LightEvent_Wait(&a->done);
    return (s16 *)b->data_vaddr;
}

void os_audio_submit(OsAudio *a) {
    ndspWaveBuf *b = &a->buf[a->next];
    DSP_FlushDataCache(b->data_vaddr, a->frames * 4);
    ndspChnWaveBufAdd(0, b);
    a->next = (a->next + 1) % AUDIO_BUFS;
}
