/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Col4 {
    u8 a, b, c, d;
} Col4;

typedef struct Rec {
    Col4 col;
    s32 e;
    s32 f;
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
    s32 x0;
    s32 count;
    s32 x8;
    s32 base;
    s32 x10;
    s32 x14;
} T1;

typedef struct T2 {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 stride;
    s32 x10;
    s32 x14;
} T2;

extern Rec data_021319c0;
extern T1 data_0213d8bc[];
extern T2 data_0211e71c[];
extern Ent *data_0213d86c[];

void func_0210823c(Rec *dst, Rec *src);
u16 func_0204dae8(s32 a, s32 b);
u8 func_0203b6b0(s32 a, s32 b, Rec *c);
void func_0204db94(s32 a, s32 b);

void func_0204e048(s32 arg0) {
    Rec def;
    s32 i;
    s32 j;
    Ent *e;
    s32 stride;
    u8 r;
    T1 *t1;
    T2 *t2;

    func_0210823c(&def, &data_021319c0);
    def.i = 0;
    t1    = data_0213d8bc;
    t2    = data_0211e71c;
    for (i = 0; i < 4; i++, t1++, t2++) {
        for (j = 0; j < t1->count; j++) {
            e = &data_0213d86c[i][j];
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
                    e->r.col  = def.col;
                    e->r.e    = def.e;
                    e->r.f    = def.f;
                    e->r.g    = def.g;
                    e->r.h    = def.h;
                    e->r.i    = def.i;
                    e->r.j    = def.j;
                    e->r.k    = def.k;
                    e->r.l    = def.l;
                    e->active = 0;
                    func_0203b6b0(j * t2->stride + t1->base, 0x14, &def);
                }
            }
        }
        func_0204db94(arg0, i);
    }
}
