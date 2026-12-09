/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[4];
    u8 f4;
    u8 k;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 a;
    u8 fl;
    u8 p2[5];
    u8 m : 2;
    u8 n : 2;
    u8 rest : 4;
    u16 t;
    u8 p3[0xc];
} E;

typedef struct {
    u8 p0[6];
    u8 f6;
    u8 p7[0x1d];
} X;

typedef struct {
    u8 p0[8];
    u8 b8;
} Z;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 p3[6];
    u8 f9;
    u8 pa[2];
    u8 *fc;
    u8 *f10;
    Z *z[3];
} Q;

typedef struct {
    u8 f0;
    u8 f1;
    u8 p2[3];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 slot;
    u8 p9[0x19];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    X *xs;
    Q *q;
    u8 p8[0x33];
    u8 f3b;
    C ch[0x40];
    E es[1];
} G;

extern G *data_021424d4;
extern u8 data_02142848[];
extern u8 data_02142e7c[];

void func_02046384(void *, s32, s32);
void func_020d0e9c(u8, u32);
void func_020d25f8(s32);
u8 func_020d3b54(void);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

void func_020d2720(s32 arg0, s32 arg1) {
    C *e;
    Q *b;
    E *q;
    E *t;
    G *g;
    s32 i;
    u8 key1;
    u8 key2;

    q = 0;
    g = data_021424d4;
    e = &g->ch[arg0];
    b = &g->q[e->f1];
    if (e->slot != 0xff) {
        q = GetE(g, e->slot);
    }
    if (e->f22 & 1) {
        if (e->f0 == 0x7e) {
            func_020d0e9c(e->slot, 0);
            e->slot = 0xff;
            return;
        }
        if (e->f0 == 0x7f) {
            func_020d0e9c(e->slot, 0x12);
            return;
        }
        if (e->f0 < 0x78 && arg1 == 0) {
            if (q != 0) {
                func_020d0e9c(e->slot, q->n);
            }
            switch (b->f1) {
                case 0:
                    break;
                case 1:
                    key1 = b->fc[e->f0];
                    for (i = data_02142848[0x10] - 1; i >= 0; i--) {
                        if (arg0 == data_021424d4->es[i].a && key1 == data_021424d4->es[i].f8) {
                            func_020d0e9c((u8) i, b->f2);
                        }
                    }
                    break;
                case 2:
                    key2 = b->f10[e->f0];
                    for (i = data_02142848[0x10] - 1; i >= 0; i--) {
                        if (arg0 == data_021424d4->es[i].a && key2 == data_021424d4->es[i].f9) {
                            func_020d0e9c((u8) i, b->f2);
                        }
                    }
                    break;
                case 3:
                    for (i = data_02142848[0x10] - 1; i >= 0; i--) {
                        if (arg0 == data_021424d4->es[i].a && e->f1 == data_021424d4->es[i].k) {
                            func_020d0e9c((u8) i, b->f2);
                        }
                    }
                    break;
            }
            e->slot = func_020d3b54();
            if (e->slot != 0xff) {
                data_02142e7c[e->slot] = data_021424d4->f3b;
            }
            if (e->slot != 0xff) {
                q = GetE(data_021424d4, e->slot);
            } else {
                q = 0;
            }
        }
    }
    if ((e->f22 & 3) && e->f1 != 0) {
        e->f5 = data_021424d4->xs[b->f10[e->f0]].f6;
        if (e->f0 < 0x78) {
            u8 v = b->f9;
            if (!(v & 0x80)) {
                e->f7 = v;
            }
        }
        if (e->slot != 0xff) {
            if (arg1 == 0) {
                if (e->slot != 0xff) {
                    t = GetE(data_021424d4, e->slot);
                    func_02046384(t, 0, 0x20);
                    t->a = 0xff;
                    t->n = 0;
                    t->t = 0x400;
                }
                func_020d25f8(arg0);
                for (i = 0; i < 3; i++) {
                    if (b->z[i] != 0 && (b->z[i]->b8 & 1)) {
                        q->fl |= 8 << i;
                    }
                }
                return;
            }
            q->f6 = e->f5;
            q->f7 = e->f7;
            q->m |= 2;
        }
    }
}
