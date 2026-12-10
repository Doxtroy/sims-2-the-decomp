/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[0x5f];
    u8 b5f;
    u8 pad60[0x22c8 - 0x60];
    s32 mode;
    u8 pad22cc[0x44d4 - 0x22cc];
    s32 t44d4;
    u8 pad44d8[0x480c - 0x44d8];
    s32 now;
} G;

typedef struct {
    u8 id;
    u8 val;
} Pair;

typedef struct {
    u8 pad0[0x218];
    u32 bits[2];
    volatile s32 t[33];
    u8 pad2a4[0x2c8 - 0x2a4];
    s32 c2c8;
    s32 t2cc;
    s32 c2d0;
    s32 t2d4;
    s32 pad2d8;
    s32 t2dc;
    u8 pad2e0[0x336 - 0x2e0];
    Pair pairs[1];
} Obj;

extern G *data_0213e434;

s32 func_02064644(G *g, s32 id);
s32 func_0204c928(s32 n);
void func_020828ac(void *p, s32 a, s32 b);
void func_0206466c(G *g, s32 a, s32 b);

typedef struct {
    u8 pad[0xdc];
    u8 fdc;
} S21dc;
static inline u8 *Sub(G *g) {
    return (u8 *) g + 0x21dc;
}
static inline s32 Lookup(Obj *o, s32 id) {
    s32 j;
    for (j = 0; j < 1; j++) {
        if (id == o->pairs[j].id) {
            return o->pairs[j].val;
        }
    }
    return 0x58;
}

static inline void SetBit(u32 *bits, s32 n) {
    u32 mask     = 1 << (n & 31);
    bits[n >> 5] = (bits[n >> 5] & ~mask) | mask;
}

void func_020730dc(Obj *o) {
    s32 i;
    s32 c;

    if (o->c2c8 != 0 && data_0213e434->now > o->t2cc) {
        o->c2c8 = o->c2c8 - 1;
        if (o->c2c8 != 0) {
            o->t2cc = data_0213e434->now + (data_0213e434->b5f * 0x1c20 + 0x3f480);
        }
    }
    if (func_02064644(data_0213e434, 0x26) != 0 && o->c2d0 >= 5 && data_0213e434->now > o->t2d4) {
        o->c2d0 = o->c2d0 - 5;
        if (o->c2d0 >= 5) {
            o->t2d4 = data_0213e434->now + 0x93a80;
        }
    }
    if (data_0213e434->mode == 3 && o->t2dc + 0x15180 < data_0213e434->now) {
        if (func_0204c928(0x32) != 0) {
            func_020828ac((u8 *) ((u32) data_0213e434 + 0x21dc) + 0xdc, 3, 1);
        }
        o->t2dc = data_0213e434->now - 0x15108;
    }
    for (i = 0; i < 0x21; i++) {
        if (o->t[i] != (s32) 0x80000000 && data_0213e434->now >= o->t[i]) {
            SetBit(o->bits, i);
            c = Lookup(o, i);
            if (c != 0x58) {
                func_0206466c(data_0213e434, c, 1);
                if (i == o->pairs[0].id) {
                    o->pairs[0].id  = 0x21;
                    o->pairs[0].val = 0x58;
                }
            }
            if (i == 0x1c) {
                data_0213e434->t44d4 = data_0213e434->now;
            }
            o->t[i] = 0x80000000;
        }
    }
}
