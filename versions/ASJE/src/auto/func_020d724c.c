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
    u32 data;
    s32 pos;
    s32 f8;
    u16 vol;
    u16 fe;
    u32 f10;
    u32 f14;
} Chan;

typedef struct {
    u8 pad[0x12];
    u16 x12;
} Cfg;

typedef struct {
    s32 x0;
    u8 pad[0x14];
} Chn;

extern Ent data_021427b4[];
extern Chan data_02142408[];
extern Cfg data_02142708;
extern Chn data_02142410[];

void func_020fd5f8(s32);
void func_020fd150(s32, s32);

static inline s32 valid(u32 h) {
    Ent *e;
    if (h != 0xFFFFFFFF) {
        e = &data_021427b4[h & 0xFF];
        if ((h & 0xFF) < 0x10 && e->p != 0 && e->id == (h >> 8) && e->state <= 1) {
            return 1;
        }
    }
    return 0;
}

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

void func_020d724c(u32 h, s32 t) {
    Ent *e;
    Chan *c;
    u32 a;
    u32 b;

    if (!valid(h)) {
        return;
    }
    e = &data_021427b4[h & 0xFF];
    if (e->b0 == 0 && (e->timer & 0x80000000) != (t & 0x80000000)) {
        c = &data_02142408[e->ch];
        if (t < 0) {
            b = 0;
            if (e->flags & 0x10) {
                c->f14 = e->loopStart - e->loopLen;
                a      = e->loopLen;
            } else {
                a = e->len;
            }
        } else {
            a = 0;
            if (e->flags & 0x10) {
                c->f14 = e->loopLen - e->loopStart;
                b      = e->loopLen;
            } else {
                b = e->len;
            }
        }
        if (e->flags & 2) {
            c->data = (((u32) e->p >> 1) | 0x80000000) + a;
            c->f10  = (((u32) e->p >> 1) | 0x80000000) + b;
        } else {
            c->data = e->p + a;
            c->f10  = e->p + b;
        }
    }
    e->timer = t;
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
        func_020fd5f8(1);
        t                            = e->timer;
        *(volatile u16 *) 0x04000280 = 0;
        *(volatile u32 *) 0x04000290 = 0xFFB0FF;
        *(volatile u64 *) 0x04000298 = (u32) t;
        while (*(volatile u16 *) 0x04000280 & 0x8000) {
        }
        func_020fd150(1 << e->ch, *(volatile s32 *) 0x040002A0);
    } else {
        SetDiv64_32((s64) e->timer << 16, data_02142708.x12);
        data_02142410[e->ch].x0 = GetDiv32();
    }
}
