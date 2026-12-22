/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} Fx32;
typedef struct {
    s32 x, y, z;
} Vec3;
typedef struct {
    u16 h;
    u16 pad;
    Vec3 v;
} Elem;
typedef struct {
    u8 n;
    u8 pad;
    u16 a;
    u16 b;
    u16 pad2;
    Elem e[3];
} Key;
typedef struct {
    u8 n;
    u8 pad[3];
    Key *keys;
} Track;

void func_02085c08(u16 *, u16 *);
void func_02085bd0(Elem *, Elem *);
void func_01ffc328(Vec3 *);
u16 func_0208548c(u16, u16, Fx32);

static inline s32 fxmul(s64 a, s64 b) {
    return (s32) ((a * b + 0x800) >> 12);
}

/* c0..c6: dead Fx32/Vec3 temporaries of the original inline operators (sp+0x24..0x8b) */
void func_0208582c(void *self, Track *a, Key *out, Fx32 t) {
    u8 c0[4];
    u8 c1[4];
    u8 c2[12];
    u8 c3[12];
    u8 c4[12];
    u8 c5[12];
    u8 tq[12];
    u8 c6[36];
    u32 idx;
    Key *k0;
    Key *k1;
    Key *k;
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
        func_02085c08(&out->a, &k->a);
        func_02085c08(&out->b, &k->b);
        func_02085bd0(&out->e[0], &k->e[0]);
        func_02085bd0(&out->e[1], &k->e[1]);
        func_02085bd0(&out->e[2], &k->e[2]);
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
    *(s32 *) (c1 + 0x0) = nn;
    *(s32 *) (c3 + 0x0) = nn;
    nxt                 = idx + 1;
    if (nxt >= n) {
        nxt -= n;
    }
    k0                  = &a->keys[idx];
    k1                  = &a->keys[nxt];
    frac                = fxmul(tv, nn) - (idx << 12);
    *(s32 *) (c2 + 0x4) = nn;
    *(s32 *) (c3 + 0x8) = nn;
    *(s32 *) (c2 + 0x0) = frac;
    *(s32 *) (c3 + 0x4) = frac;
    t.v                 = frac;
    *(s32 *) (c2 + 0x8) = idx << 12;
    *(s32 *) (c4 + 0x0) = idx << 12;
    out->n              = k0->n;
    out->a              = func_0208548c(k0->a, k1->a, t);
    out->b              = func_0208548c(k0->b, k1->b, t);
    i                   = 0;
    n2                  = out->n;
    if (i < n2) {
        tv                  = t.v;
        *(s32 *) (tq + 0x8) = tv;
        *(s32 *) (tq + 0x4) = tv;
        *(s32 *) (tq + 0x0) = tv;
        if (i < n2) {
            do {
                *(u16 *) (c0 + 0x0)  = func_0208548c(k0->e[i].h, k1->e[i].h, t);
                out->e[i].h          = *(u16 *) (c0 + 0x0);
                z0                   = k0->e[i].v.z;
                *(s32 *) (c6 + 0xc)  = z0;
                *(s32 *) (c5 + 0x8)  = z0;
                dz                   = k1->e[i].v.z - z0;
                y0                   = k0->e[i].v.y;
                *(s32 *) (c6 + 0x10) = y0;
                *(s32 *) (c5 + 0x4)  = y0;
                dy                   = k1->e[i].v.y - y0;
                x0                   = k0->e[i].v.x;
                *(s32 *) (c6 + 0x14) = x0;
                *(s32 *) (c5 + 0x0)  = x0;
                dx                   = k1->e[i].v.x - x0;
                *(s32 *) (c6 + 0x0)  = z0;
                mz                   = fxmul(dz, tv);
                rz                   = mz + *(s32 *) (c6 + 0x0);
                *(s32 *) (c6 + 0x20) = rz;
                *(s32 *) (c6 + 0x4)  = y0;
                my                   = fxmul(dy, tv);
                ry                   = my + *(s32 *) (c6 + 0x4);
                *(s32 *) (c6 + 0x1c) = ry;
                *(s32 *) (c6 + 0x8)  = x0;
                mx                   = fxmul(dx, tv);
                rx                   = mx + *(s32 *) (c6 + 0x8);
                *(s32 *) (c6 + 0x18) = rx;
                out->e[i].v.x        = rx;
                *(s32 *) (c4 + 0x4)  = *(s32 *) (c6 + 0x1c);
                out->e[i].v.y        = *(s32 *) (c6 + 0x1c);
                *(s32 *) (c4 + 0x8)  = *(s32 *) (c6 + 0x20);
                out->e[i].v.z        = *(s32 *) (c6 + 0x20);
                func_01ffc328(&out->e[i].v);
            } while (++i < out->n);
        }
    }
}
