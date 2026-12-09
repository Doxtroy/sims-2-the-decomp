/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[6];
    u8 f6;
    u8 f7;
    u8 p8[9];
    u8 m : 2;
    u8 n : 2;
    u8 rest : 4;
    u8 p12[0xe];
} E;

typedef struct {
    u8 p0[0x14];
    s32 f14;
    u8 p18[0xc];
} X;

typedef struct {
    u8 p0[0xc];
    u8 *fc;
    u8 *f10;
    u8 p14[0xc];
} Q;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 p3[2];
    u8 f5;
    u8 p6;
    u8 f7;
    u8 slot;
    u8 p9[3];
    s32 fc;
    s8 f10;
    u8 f11;
    u8 p12[2];
    s8 f14;
    u8 p15[0xd];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    X *xs;
    Q *q;
    u8 p8[0x34];
    C ch[0x40];
    E es[1];
} G;

extern G *data_021424d4;
extern u8 data_02127b70[];
extern s32 *data_02136bac;

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

void func_020d23a4(u8 idx) {
    C *e;
    E *q;
    u8 v;
    u8 fl;
    s32 t;

    e = &data_021424d4->ch[idx];
    if (e->slot != 0xff) {
        q = GetE(data_021424d4, e->slot);
    } else {
        q = 0;
    }
    fl = e->f22;
    if (!(fl & 4)) {
        return;
    }
    v = e->f2;
    if (v <= 0x40) {
        e->f5 = v;
        if (q == 0) {
            return;
        }
        q->f6 = e->f5;
        q->m |= 2;
        return;
    }
    if (v <= 0x4a) {
        e->f5 += v - 0x41;
        if (e->f5 > 0x40) {
            e->f5 = 0x40;
        }
        if (q == 0) {
            return;
        }
        q->f6 = e->f5;
        q->m |= 2;
        return;
    }
    if (v <= 0x54) {
        if (e->f5 > v - 0x4b) {
            e->f5 = e->f5 - (v - 0x4b);
        } else {
            e->f5 = 0;
        }
        if (q == 0) {
            return;
        }
        q->f6 = e->f5;
        q->m |= 2;
        return;
    }
    if (v <= 0x5e) {
        e->f22 |= 0x20;
        return;
    }
    if (v <= 0x68) {
        e->f22 |= 0x20;
        return;
    }
    if (v <= 0x72) {
        if (v != 0x69) {
            e->f10 = (v - 0x69) * 4;
        }
        e->f22 |= 0x20;
        return;
    }
    if (v <= 0x7c) {
        if (v != 0x73) {
            e->f10 = (v - 0x73) * 4;
        }
        e->f22 |= 0x20;
        return;
    }
    if (v <= 0xc0) {
        e->f7 = v - 0x80;
        if (q != 0) {
            q->f7 = e->f7;
            q->m |= 2;
        }
        return;
    }
    if (v <= 0xca) {
        if (e->f1 != 0 && e->f0 < 0x78 && (fl & 1)) {
            if (v != 0xc1) {
                e->f11 = data_02127b70[v - 0xc1];
            }
            t     = data_021424d4->xs[data_021424d4->q[e->f1].f10[e->f0]].f14 / 64;
            t     = t * (data_02136bac[data_021424d4->q[e->f1].fc[e->f0]] / 64);
            e->fc = t / 16;
            e->f22 |= 0x20;
        }
        return;
    }
    if (v <= 0xd4) {
        if (v != 0xcb) {
            e->f14 = (v - 0xcb) * 4;
        }
        e->f22 |= 0x20;
    }
}
