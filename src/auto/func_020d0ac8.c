/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s32 vs32;

static inline void CP_SetDiv32_32(u32 numer, u32 denom) {
    *(vu16 *) 0x04000280 = 0;
    *(vu32 *) 0x04000290 = numer;
    *(vu64 *) 0x04000298 = denom;
}
static inline void CP_WaitDiv(void) {
    while (*(vu16 *) 0x04000280 & 0x8000) {
    }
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
    union {
        u32 w;
        s16 h;
    } u;
    u8 pad[0x14];
} V54;

typedef struct {
    s16 h;
    u8 pad[0x16];
} V56;

extern u8 *data_021424d4;
extern V54 data_02142554[];
extern V56 data_02142556[];
extern u8 data_02142ea8[];

void func_020d0ac8(s32 idx) {
    u8 *base = data_021424d4;
    u8 *slot = base + 0x93C + (idx << 5);
    Env *env = NULL;
    u8 k     = 0;
    s32 vol;
    s32 pan;
    u8 r;

    if (slot[0xA] == 0xFF) {
        return;
    }
    if ((slot[0x10] & 0x80) && (base + 0x3C + slot[0xA] * 0x24)[3] == 9) {
        data_02142554[idx].u.w = 0;
        return;
    }
    if (slot[0xB] & 8) {
        s32 t0;
        s32 dt;
        env = *(Env **) (*(u8 **) (base + 4) + (slot[5] << 5) + 0x14);
        k   = slot[0x16];
        t0  = env->times[k];
        dt  = (&env->times[k])[1] - t0;
        CP_SetDiv32_32(((*(u16 *) (slot + 0x14) - t0) * ((&env->vals[k])[1] - env->vals[k])) << 8, dt);
    }
    vol = ((*(u8 **) data_021424d4 + slot[9] * 0x24)[4] *
           ((*(u8 **) (data_021424d4 + 4) + (slot[5] << 5))[8] * (data_02142ea8[4] * data_021424d4[0x2C]))) >>
          19;
    vol = (vol * (*(u16 *) (slot + 0x12) * (data_021424d4[0x38] * (data_021424d4 + 0x3C + slot[0xA] * 0x24)[6]))) >> 23;
    if (slot[0xB] & 8) {
        CP_WaitDiv();
        vol = vol * (*(vs32 *) 0x040002A0 + (env->vals[k] << 8));
        vol = (vol * slot[6]) >> 4;
    } else {
        vol = vol * (slot[6] << 10);
    }
    if (slot[0xB] & 0x10) {
        s32 t0;
        s32 dt;
        env = *(Env **) (*(u8 **) (data_021424d4 + 4) + (slot[5] << 5) + 0x18);
        k   = slot[0x1A];
        t0  = env->times[k];
        dt  = (&env->times[k])[1] - t0;
        CP_SetDiv32_32((*(u16 *) (slot + 0x18) - t0) * ((&env->vals[k])[1] - env->vals[k]), dt);
    }
    r   = slot[7];
    pan = r + (((slot[4] - (*(u8 **) (data_021424d4 + 4) + (slot[5] << 5))[7]) *
                (s8) (*(u8 **) (data_021424d4 + 4) + (slot[5] << 5))[6]) >>
               3);
    if (slot[0xB] & 0x10) {
        s32 m;
        CP_WaitDiv();
        m = *(vs32 *) 0x040002A0 + env->vals[k];
        if (r < 0x20) {
            m *= r;
        } else {
            m *= 0x40 - r;
        }
        pan += m >> 5;
    }
    if (pan < 0) {
        pan = 0;
    } else if (pan > 0x40) {
        pan = 0x40;
    }
    data_02142554[idx].u.h = (vol * (0x40 - pan)) >> 15;
    data_02142556[idx].h   = (vol * pan) >> 15;
    ((MB *) (slot + 0x11))->m &= ~2;
}
