/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Col4 {
    u8 a, b, c, d;
} Col4;

typedef struct Rec {
    Col4 col;
    s32 e;
    u32 f;
    u8 g, h;
    u16 i;
    u16 j;
    u8 k, l;
} Rec;

typedef struct Ent {
    Rec r;
    s32 idx;
    s32 n;
    u8 x1c;
    u8 active;
    u8 result;
    u8 computed;
} Ent;

typedef struct T1 {
    Ent **grid;
    s32 count;
    s32 size;
    s32 base;
    s32 x10;
    u32 x14;
} T1;

typedef struct T2 {
    s32 x0;
    s32 x4;
    s32 w;
    s32 stride;
    s32 x10;
    s32 x14;
} T2;

extern T1 data_0213d8bc[];
extern T2 data_0211e71c[];
extern Ent *data_0213d86c[];

u16 func_0204dae8(s32 a, s32 b);

void func_0204db94(u8 *arg0, s32 idx) {
    T1 *t = &data_0213d8bc[idx];
    s32 i;
    s32 k;
    s32 bestIdx;
    u32 best;
    s32 j;
    Ent *e;
    Ent *o;
    s32 stride;
    u8 r;

    for (i = 0; i < t->size; i++) {
        t->grid[i] = 0;
    }
    best    = 0;
    bestIdx = -1;
    for (j = 0; j < t->count; j++) {
        e      = &data_0213d86c[idx][j];
        e->x1c = 0;
        if (e->active != 0) {
            if (e->computed != 0) {
                r = e->result;
            } else {
                stride = data_0211e71c[e->idx].stride;
                e->result =
                    (u16) (func_0204dae8(e->n * stride + data_0213d8bc[e->idx].base + 0x14, stride - 0x14) - e->r.j) == 0;
                e->computed = 1;
                r           = e->result;
            }
            if (r == 0) {
                arg0[5] = 1;
            } else {
                k = e->r.g * data_0211e71c[idx].w + e->r.h;
                o = t->grid[k];
                if (o != 0) {
                    if (o->r.f < e->r.f) {
                        o->x1c     = 0;
                        e->x1c     = 1;
                        t->grid[k] = e;
                    } else {
                        e->x1c = 0;
                    }
                } else {
                    e->x1c     = 1;
                    t->grid[k] = e;
                }
                if (e->r.f > best) {
                    best    = e->r.f;
                    bestIdx = j;
                }
            }
        }
    }
    t->x14 = best;
    t->x10 = -1;
    if (t->count != 0) {
        s32 n;
        s32 m;
        for (n = 0; n < t->count; n++) {
            m = n + (bestIdx + 1);
            if (m >= t->count) {
                m -= t->count;
            }
            if (data_0213d86c[idx][m].x1c == 0) {
                t->x10 = m;
                return;
            }
        }
    }
}
