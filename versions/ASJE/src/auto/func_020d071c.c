/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u16 t;
    u8 idx;
    u8 pad;
} Tr;

typedef struct {
    u8 p0[5];
    u8 k;
    u8 p1[5];
    u8 fl;
    u8 p2[8];
    Tr tr[3];
} E;

typedef struct {
    u16 *tbl;
    s8 *s;
    u8 fl;
    u8 cnt;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Z;

typedef struct {
    u8 p0[0x14];
    Z *z[3];
} Q;

typedef struct {
    void *xs;
    Q *q;
} G;

extern G *data_02142394;

void func_020d0d60(u8 i, u32 flags);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

void func_020d071c(u8 i, s32 ch) {
    E *e;
    Z *z;
    Tr *t;
    s32 start;
    s32 end;
    s32 n;

    if (i == 0xff) {
        return;
    }
    e     = GetE(data_02142394, i);
    t     = &e->tr[ch];
    z     = data_02142394->q[e->k].z[ch];
    start = -1;
    end   = 0;
    if (!(e->fl & 2)) {
        if (z->fl & 4) {
            start = z->c;
            end   = z->d;
        } else if (z->fl & 2) {
            start = z->a;
            end   = z->b;
        }
    } else if (z->fl & 2) {
        start = z->a;
        end   = z->b;
    }
    if (start == end && t->idx == start) {
        t->idx = start;
        t->t   = z->tbl[t->idx];
        return;
    }
    t->t++;
    if (t->t >= z->tbl[t->idx + 1]) {
        t->idx++;
        if (start != -1) {
            if (t->idx >= end) {
                t->idx = start;
                t->t   = z->tbl[t->idx];
            }
        } else {
            n = z->cnt - 1;
            if (t->idx >= n) {
                t->idx = n;
                t->t   = z->tbl[t->idx];
                if (ch == 0) {
                    if (z->s[t->idx] == 0) {
                        func_020d0d60(i, 0);
                        return;
                    }
                    e->fl |= 4;
                }
            }
        }
    }
}
