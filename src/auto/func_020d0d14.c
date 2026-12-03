/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;

u32 func_020d0620(u32 f, s32 p);

static inline void CP_SetDiv64_32(u64 numer, u32 denom) {
    *(vu16 *) 0x04000280 = 2;
    *(vu64 *) 0x04000290 = numer;
    *(vu64 *) 0x04000298 = denom;
}
static inline void CP_SetDiv64_64(u64 numer, u64 denom) {
    *(vu16 *) 0x04000280 = 2;
    *(vu64 *) 0x04000290 = numer;
    *(vu64 *) 0x04000298 = denom;
}
static inline void CP_WaitDiv(void) {
    while (*(vu16 *) 0x04000280 & 0x8000) {
    }
}
static inline s32 CP_GetDivResult32(void) {
    return (s32) * (vu32 *) 0x040002A0;
}

typedef struct {
    u16 *times;
    s8 *vals;
} Env;

typedef struct {
    u8 m : 2;
    u8 rest : 6;
} MB;

typedef struct {
    u8 pad[0x10];
    u16 pad2;
    u16 timer;
} G848;

typedef struct {
    u32 res;
    u8 pad[0x14];
} G550;

extern u8 *data_021424d4;
extern s8 *data_02136bb0[];
extern G848 data_02142848;
extern G550 data_02142550[];

void func_020d0d14(s32 idx) {
    u8 *base  = data_021424d4;
    u8 *slot  = base + 0x93C + (idx << 5);
    s32 pitch = 0;
    u8 *e;
    u32 freq;
    u8 d;
    u8 fl;

    if (slot[0xA] == 0xFF) {
        return;
    }
    e    = base + 0x3C + slot[0xA] * 0x24;
    freq = *(u32 *) slot;
    d    = slot[0xD];
    if (d != 0) {
        pitch += (d * data_02136bb0[(*(u8 **) base + slot[9] * 0x24)[0x23]][slot[0xE]]) >> 6;
    }
    fl = e[0x22];
    if (((fl & 0x10) && (e[3] == 8 || e[3] == 0x15)) || ((fl & 0x20) && e[2] >= 0xCB && e[2] <= 0xD4)) {
        s32 sh;
        if (base[0x2F] & 0x10) {
            sh = 7;
        } else {
            sh = 8;
        }
        pitch += (e[0x15] * data_02136bb0[((MB *) (e + 0x21))->m][slot[0xF]]) >> sh;
    }
    if (slot[0xB] & 0x20) {
        Env *env = *(Env **) (*(u8 **) (base + 4) + (slot[5] << 5) + 0x1C);
        s32 k    = slot[0x1E];
        s32 v0   = env->vals[k];
        s32 t0   = env->times[k];
        s32 q    = ((*(u16 *) (slot + 0x1C) - t0) * (env->vals[k + 1] - v0) << 8) / (env->times[k + 1] - t0);
        pitch += ((q + (v0 << 8)) << 5) / 0x100;
    }
    freq = func_020d0620(freq, pitch);
    CP_SetDiv64_64((u64) freq << 16, data_02142848.timer);
    CP_WaitDiv();
    data_02142550[idx].res = CP_GetDivResult32();
    ((MB *) (slot + 0x11))->m &= ~1;
}
