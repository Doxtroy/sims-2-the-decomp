/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[5];
    u8 k;
    u8 p1[3];
    u8 x;
    u8 a;
    u8 fl;
    u8 p2[5];
    u8 m : 2;
    u8 rest : 6;
    u16 t;
    u8 p3[0xc];
} E;

typedef struct {
    u8 p0[8];
    u8 slot;
    u8 p1[0x1b];
} Y;

typedef struct {
    u32 f0;
    u8 p4;
    u8 b5;
    u8 p6[2];
    u32 f8;
    u32 fc;
    u32 f10;
    u8 p14[0x10];
} X;

typedef struct {
    u8 p0[8];
    u8 b8;
} Z;

typedef struct {
    u8 p0[0x14];
    Z *z;
    u8 p18[8];
} Q;

typedef struct {
    X *xs;
    Q *q;
    u8 p8[0x34];
    Y ys[1];
} G;

typedef struct {
    u32 v[6];
} C;

extern G *data_02142394;
extern C data_02142408[];
extern C data_02142418[];
extern C data_0214241c[];
extern u8 data_02142d3c[];

void func_020d6ff0(u8 i);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

void func_020d0d60(u8 i, u32 flags) {
    u8 keep;
    E *e;
    C *c;
    X *x;
    Z *z;

    keep = (flags & 0x10) ? 1 : 0;
    if (i == 0xff) {
        return;
    }
    e = GetE(data_02142394, i);
    c = &data_02142408[i];
    if (c->v[0] != 0 && (u8) (flags & ~0x10) != 0) {
        x = &data_02142394->xs[e->x];
        if (x->b5 & 0x10) {
            data_02142418[i].v[0] = x->f0 + x->f10;
            data_0214241c[i].v[0] = x->f10 - x->fc;
        } else {
            data_02142418[i].v[0] = x->f0 + x->f8;
            data_0214241c[i].v[0] = 0;
        }
        if (c->v[0] >= data_02142418[i].v[0]) {
            func_020d6ff0(i);
            if (e->a != 0xff) {
                if (i == data_02142394->ys[e->a].slot) {
                    data_02142394->ys[e->a].slot = 0xff;
                }
            }
            e->a             = 0xff;
            data_02142d3c[i] = 3;
            return;
        }
    }
    if (e->a != 0xff) {
        if (i == data_02142394->ys[e->a].slot && keep == 0) {
            data_02142394->ys[e->a].slot = 0xff;
        }
    }
    flags &= ~0x10;
    switch ((u8) flags) {
        case 0:
            func_020d6ff0(i);
            e->a             = 0xff;
            e->fl            = 0;
            e->m             = 0;
            data_02142d3c[i] = 3;
            return;
        case 1:
            e->fl |= 2;
            return;
        case 2:
            e->fl |= 2;
            z = data_02142394->q[e->k].z;
            if (z == 0 || (z->b8 & 2) || !(e->fl & 8)) {
                e->fl |= 4;
            }
            return;
        case 3:
            e->fl |= 6;
            return;
    }
}
