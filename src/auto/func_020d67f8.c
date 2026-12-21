/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 p;
    u8 pad4;
    u8 flags;
    s8 vol;
    u8 pad7;
    u16 id;
    u8 ch;
    u8 b0 : 1;
    u8 state : 6;
    u8 b7 : 1;
    u32 len;
    u32 loopStart;
    u32 loopLen;
    s32 timer;
    u8 rest[0x44 - 0x1c];
} Ent;

typedef struct {
    u8 pad[0x12];
    u16 x12;
} Cfg;

typedef struct {
    s32 x0;
    u8 pad[0x14];
} Chn;

extern Ent data_021428f4[];
extern Cfg data_02142848;
extern Chn data_02142550[];

void func_020fd734(s32);
void func_020fd1d4(s32, s32, s32, s32, u32, u32, s32, s32, s32, s32);
void func_020d64d0(u32);
void func_020fd28c(s32, s32);

static inline void SetDiv64_32(s64 num, u32 den) {
    *(volatile u16 *) 0x04000280 = 2;
    *(volatile s64 *) 0x04000290 = num;
    *(volatile u64 *) 0x04000298 = den;
}

static inline s32 GetDiv32(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
    return *(volatile s32 *) 0x040002A0;
}

void func_020d67f8(u32 h) {
    u8 fl;
    u32 len;
    u32 start;
    u32 end;
    s32 loop;
    s32 fmt;
    s32 t;
    Ent *e;

    e  = &data_021428f4[h & 0xFF];
    fl = e->flags;
    if (fl & 0x10) {
        len   = e->loopLen;
        start = e->loopStart;
        loop  = 1;
    } else {
        len   = e->len;
        loop  = 2;
        start = 0;
    }
    if (fl & 8) {
        start >>= 3;
        end = (len + 7) >> 3;
        fmt = 2;
    } else if (!(fl & 2)) {
        start >>= 2;
        end = (len + 3) >> 2;
        fmt = 0;
    } else {
        start >>= 1;
        end = (len + 1) >> 1;
        fmt = 1;
    }
    func_020fd734(1);
    func_020fd1d4(e->ch, fmt, e->p, loop, start, end - start, 0, 0, 0x10, 0);
    func_020d64d0(h);
    if (h == 0xFFFFFFFF) {
        return;
    }
    if (e->p == 0) {
        return;
    }
    if (e->state != 0) {
        return;
    }
    if (e->b0 == 1) {
        func_020fd734(1);
        t                            = e->timer;
        *(volatile u16 *) 0x04000280 = 0;
        *(volatile u32 *) 0x04000290 = 0xFFB0FF;
        *(volatile u64 *) 0x04000298 = (u32) t;
        while (*(volatile u16 *) 0x04000280 & 0x8000) {
        }
        func_020fd28c(1 << e->ch, *(volatile s32 *) 0x040002A0);
    } else {
        SetDiv64_32((s64) e->timer << 16, data_02142848.x12);
        data_02142550[e->ch].x0 = GetDiv32();
    }
}
