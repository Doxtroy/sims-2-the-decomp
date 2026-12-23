/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02085954Fx {
    s32 v;
} Func02085954Fx;

typedef struct Func02085954Vec {
    s32 x;
    s32 y;
    s32 z;
} Func02085954Vec;

typedef struct Func02085954Elem {
    u16 h;
    u16 unk_02;
    Func02085954Vec v;
} Func02085954Elem;

typedef struct Func02085954Key {
    u8 n;
    u8 unk_01;
    u16 a;
    u16 b;
    u16 unk_06;
    Func02085954Elem e[3];
} Func02085954Key;

typedef struct Func02085954Track {
    u8 n;
    u8 unk_01[3];
    Func02085954Key *keys;
} Func02085954Track;

void func_02085d30(u16 *, u16 *);
void func_02085cf8(Func02085954Elem *, Func02085954Elem *);
void func_01ffc328(Func02085954Vec *);
u16 func_020855b4(u16, u16, Func02085954Fx);

static inline s32 fxmul(s64 a, s64 b) {
    return (s32) ((a * b + 0x800) >> 12);
}

/* c0..c6, tq: Fx32/Vec3 temporaries of the original inline operators (sp+0x24..0x8b). The binary keeps their dead
   stores; with typed locals (arrays, structs, a union) the compiler drops them, so they stay raw buffers. */
void func_02085954(void *self, Func02085954Track *a, Func02085954Key *out, Func02085954Fx t) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[12];
    u8 c3[12];
    u8 c4[12];
    u8 c5[12];
    u8 tq[12];
    u8 c6[36];
    u32 idx;
    Func02085954Key *k0;
    Func02085954Key *k1;
    Func02085954Key *k;
    s32 n;
    s32 x0;
    u32 nxt;
    s32 nn;
    s32 frac;
    s32 i;
    s32 tv;
    s32 y0;
    s32 z0;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 mx;
    s32 my;
    s32 mz;
    s32 n2;

    n = a->n;
    if (n == 0) {
        return;
    }
    if (n == 1) {
        k      = a->keys;
        out->n = k->n;
        func_02085d30(&out->a, &k->a);
        func_02085d30(&out->b, &k->b);
        func_02085cf8(&out->e[0], &k->e[0]);
        func_02085cf8(&out->e[1], &k->e[1]);
        func_02085cf8(&out->e[2], &k->e[2]);
        for (i = 0; i < out->n; i++) {
            func_01ffc328(&out->e[i].v);
        }
        return;
    }
    tv  = t.v;
    nn  = n << 12;
    idx = (s32) (((s64) tv * nn + 0x800) >> 12) >> 12;
    if (idx >= n) {
        idx -= n;
    }
    ((s32 *) c1)[0] = nn;
    ((s32 *) c3)[0] = nn;
    nxt             = idx + 1;
    if (nxt >= n) {
        nxt -= n;
    }
    k0              = &a->keys[idx];
    k1              = &a->keys[nxt];
    frac            = fxmul(tv, nn) - (idx << 12);
    ((s32 *) c2)[1] = nn;
    ((s32 *) c3)[2] = nn;
    ((s32 *) c2)[0] = frac;
    ((s32 *) c3)[1] = frac;
    t.v             = frac;
    ((s32 *) c2)[2] = idx << 12;
    ((s32 *) c4)[0] = idx << 12;
    out->n          = k0->n;
    out->a          = func_020855b4(k0->a, k1->a, t);
    out->b          = func_020855b4(k0->b, k1->b, t);
    i               = 0;
    n2              = out->n;
    if (i < n2) {
        tv                          = t.v;
        ((Func02085954Vec *) tq)->z = tv;
        ((Func02085954Vec *) tq)->y = tv;
        ((Func02085954Vec *) tq)->x = tv;
        if (i < n2) {
            do {
                *(u16 *) c0                 = func_020855b4(k0->e[i].h, k1->e[i].h, t);
                out->e[i].h                 = *(u16 *) c0;
                z0                          = k0->e[i].v.z;
                ((s32 *) c6)[3]             = z0;
                ((Func02085954Vec *) c5)->z = z0;
                dz                          = k1->e[i].v.z - z0;
                y0                          = k0->e[i].v.y;
                ((s32 *) c6)[4]             = y0;
                ((Func02085954Vec *) c5)->y = y0;
                dy                          = k1->e[i].v.y - y0;
                x0                          = k0->e[i].v.x;
                ((s32 *) c6)[5]             = x0;
                ((Func02085954Vec *) c5)->x = x0;
                dx                          = k1->e[i].v.x - x0;
                ((s32 *) c6)[0]             = z0;
                mz                          = fxmul(dz, tv);
                rz                          = mz + ((s32 *) c6)[0];
                ((s32 *) c6)[8]             = rz;
                ((s32 *) c6)[1]             = y0;
                my                          = fxmul(dy, tv);
                ry                          = my + ((s32 *) c6)[1];
                ((s32 *) c6)[7]             = ry;
                ((s32 *) c6)[2]             = x0;
                mx                          = fxmul(dx, tv);
                rx                          = mx + ((s32 *) c6)[2];
                ((s32 *) c6)[6]             = rx;
                out->e[i].v.x               = rx;
                ((s32 *) c4)[1]             = ((s32 *) c6)[7];
                out->e[i].v.y               = ((s32 *) c6)[7];
                ((s32 *) c4)[2]             = ((s32 *) c6)[8];
                out->e[i].v.z               = ((s32 *) c6)[8];
                func_01ffc328(&out->e[i].v);
            } while (++i < out->n);
        }
    }
}
