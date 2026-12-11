/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[0x44d4];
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
    u8 pad220[0x336 - 0x220];
    Pair pairs[1];
} Obj;

extern G *data_0213e434;

void func_0206466c(G *g, s32 a, s32 b);

static inline s32 Lookup(Obj *o, s32 id) {
    s32 j;
    for (j = 0; j < 1; j++) {
        if (id == o->pairs[j].id) {
            return o->pairs[j].val;
        }
    }
    return 0x58;
}

void func_020734a0(Obj *o, s32 id, s32 on) {
    s32 c;

    o->bits[id >> 5] = (o->bits[id >> 5] & ~(1 << (id & 31))) | (on << (id & 31));
    c                = Lookup(o, id);
    if (c != 0x58) {
        func_0206466c(data_0213e434, c, 1);
        if (id == o->pairs[0].id) {
            o->pairs[0].id  = 0x21;
            o->pairs[0].val = 0x58;
        }
    }
    if (id == 0x1c && on != 0) {
        data_0213e434->t44d4 = data_0213e434->now;
    }
}
