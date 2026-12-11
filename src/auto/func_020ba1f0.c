/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u16 *data_02139e8c;
extern s16 data_0212b360[];
void func_01ffc270(void *, void *);
void func_020bb920(u8 *, void *);

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s32 Idx(s32 a) {
    return (u16) ((((s64) a * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}

void func_020ba1f0(u8 *o) {
    u8 F[0x130];
    s32 *src;
    s32 x;
    s32 y;
    s32 z;
    s32 sx;
    s32 sy;
    s32 sz;
    s32 ry;
    s32 v;
    s32 t;
    s32 d;
    s32 yaw;
    s32 k;
    s32 a1;
    s32 a2;
    s32 c;
    s32 s;
    s32 cx;
    s32 cz;
    s32 nx;
    s32 ny;
    s32 nz;
    s32 zero;
    u16 pad;

    src = *(s32 **) (o + 0x23c);
    if (src == 0) {
        return;
    }
    x                    = *(s32 *) (o + 0x0);
    zero                 = 0;
    *(s32 *) (F + 0x8c)  = x;
    *(s32 *) (F + 0xf4)  = x;
    y                    = *(s32 *) (o + 0x4);
    *(s32 *) (F + 0x90)  = y;
    *(s32 *) (F + 0xf8)  = y;
    z                    = *(s32 *) (o + 0x8);
    *(s32 *) (F + 0x94)  = z;
    *(s32 *) (F + 0xfc)  = z;
    sx                   = src[0];
    *(s32 *) (F + 0x98)  = sx;
    *(s32 *) (F + 0x100) = sx;
    sy                   = src[1];
    *(s32 *) (F + 0x9c)  = sy;
    *(s32 *) (F + 0x104) = sy;
    sz                   = src[2];
    *(s32 *) (F + 0x110) = sy;
    *(s32 *) (F + 0xa0)  = sz;
    *(s32 *) (F + 0x108) = sz;
    *(s32 *) (F + 0xa4)  = x;
    *(s32 *) (F + 0xa8)  = z;
    *(s32 *) (F + 0x4)   = zero;
    *(s32 *) (F + 0x30)  = zero;
    *(s32 *) (F + 0xac)  = sx;
    *(s32 *) (F + 0x10c) = sx;
    *(s32 *) (F + 0xb0)  = sy;
    *(s32 *) (F + 0xb4)  = sz;
    *(s32 *) (F + 0x114) = sz;
    *(s32 *) (F + 0x8)   = zero;
    *(s32 *) (F + 0x34)  = zero;
    *(s32 *) (F + 0x110) = 0;
    *(s32 *) (F + 0xb8)  = sz;
    *(s32 *) (F + 0xbc)  = zero;
    *(s32 *) (F + 0xc0)  = sx;
    *(s32 *) (F + 0x118) = x - sx;
    *(s32 *) (F + 0x11c) = *(s32 *) (F + 0x4) - *(s32 *) (F + 0x110);
    *(s32 *) (F + 0x120) = z - sz;
    func_01ffc270(F + 0x0, F + 0x118);
    pad = data_02139e8c[1];
    if (pad & 0x200) {
        v                    = *(s32 *) (o + 0x284);
        *(s32 *) (F + 0x38)  = v;
        *(s32 *) (o + 0x2b0) = *(s32 *) (o + 0x2b0) - v;
    } else if (pad & 0x100) {
        v                    = *(s32 *) (o + 0x284);
        *(s32 *) (F + 0x3c)  = v;
        *(s32 *) (o + 0x2b0) = *(s32 *) (o + 0x2b0) + v;
    }
    pad = data_02139e8c[1];
    if (pad & 0x400) {
        v                    = *(s32 *) (o + 0x280);
        *(s32 *) (F + 0x40)  = v;
        *(s32 *) (o + 0x26c) = *(s32 *) (o + 0x26c) - v;
    } else if (pad & 0x800) {
        v                    = *(s32 *) (o + 0x280);
        *(s32 *) (F + 0x44)  = v;
        *(s32 *) (o + 0x26c) = *(s32 *) (o + 0x26c) + v;
    }
    v                   = *(s32 *) (o + 0x278);
    *(s32 *) (F + 0xe8) = v;
    *(s32 *) (F + 0x48) = v;
    if (*(s32 *) (o + 0x26c) < v) {
        *(s32 *) (F + 0x4c)  = v;
        *(s32 *) (o + 0x26c) = v;
    }
    v                   = *(s32 *) (o + 0x27c);
    *(s32 *) (F + 0xec) = v;
    *(s32 *) (F + 0x50) = v;
    if (*(s32 *) (o + 0x26c) > v) {
        *(s32 *) (F + 0x54)  = v;
        *(s32 *) (o + 0x26c) = v;
    }
    t                   = 0;
    d                   = *(s32 *) (o + 0x26c);
    *(s32 *) (F + 0xf0) = d;
    *(s32 *) (F + 0x70) = d;
    k                   = 0x47;
    *(s32 *) (F + 0x18) = k;
    *(s32 *) (F + 0x68) = k;
    yaw                 = *(s32 *) (o + 0x2b0);
    a1                  = Mul(yaw, *(s32 *) (F + 0x18));
    *(s32 *) (F + 0x14) = a1;
    *(s32 *) (F + 0x6c) = a1;
    c                   = data_0212b360[(u32) ((Idx(a1) >> 4) * 2 + 1)];
    *(s32 *) (F + 0x28) = k;
    *(s32 *) (F + 0x78) = k;
    cx                  = Mul(c, d);
    nx                  = *(s32 *) (F + 0x100) + cx;
    a2                  = Mul(yaw, *(s32 *) (F + 0x28));
    s                   = data_0212b360[(Idx(a2) >> 4) * 2];
    *(s32 *) (F + 0x24) = a2;
    *(s32 *) (F + 0x7c) = a2;
    cz                  = Mul(s, d);
    *(s32 *) (F + 0x10) = cx;
    *(s32 *) (F + 0x74) = cx;
    nz                  = *(s32 *) (F + 0x108) + cz;
    ry                  = *(s32 *) (F + 0x104);
    *(s32 *) (F + 0x80) = d;
    *(s32 *) (F + 0x88) = ry;
    *(s32 *) (F + 0xc)  = nx;
    *(s32 *) (F + 0x58) = nx;
    *(s32 *) (F + 0xf4) = nx;
    *(s32 *) (F + 0x20) = cz;
    *(s32 *) (F + 0x84) = cz;
    *(s32 *) (F + 0x1c) = nz;
    *(s32 *) (F + 0x5c) = nz;
    *(s32 *) (F + 0xfc) = nz;
    ny                  = *(s32 *) (o + 0x274) + ry;
    *(s32 *) (F + 0x2c) = ny;
    *(s32 *) (F + 0x60) = ny;
    *(s32 *) (F + 0xf8) = ny;
    v                   = *(s32 *) (o + 0x0);
    *(s32 *) (F + 0xc4) = v;
    if (nx != v) {
        goto T;
    }
    v                   = *(s32 *) (o + 0x4);
    *(s32 *) (F + 0xc8) = v;
    if (ny != v) {
        goto T;
    }
    v                   = *(s32 *) (o + 0x8);
    *(s32 *) (F + 0xcc) = v;
    if (nz == v) {
        goto N;
    }
T:
    t = 1;
N:
    if (t != 0) {
        v                   = *(s32 *) (F + 0xf4);
        *(s32 *) (F + 0xd0) = v;
        *(s32 *) (o + 0x0)  = v;
        v                   = *(s32 *) (F + 0xf8);
        *(s32 *) (F + 0xd4) = v;
        *(s32 *) (o + 0x4)  = v;
        v                   = *(s32 *) (F + 0xfc);
        *(s32 *) (F + 0xd8) = v;
        *(s32 *) (o + 0x8)  = v;
        *(u8 *) (o + 0x64)  = 1;
    }
    src                  = *(s32 **) (o + 0x23c);
    v                    = src[0];
    *(s32 *) (F + 0xdc)  = v;
    *(s32 *) (F + 0x124) = v;
    y                    = src[1];
    *(s32 *) (F + 0xe0)  = y;
    *(s32 *) (F + 0x128) = y;
    v                    = src[2];
    *(s32 *) (F + 0xe4)  = v;
    *(s32 *) (F + 0x12c) = v;
    v                    = *(s32 *) (o + 0x270);
    *(s32 *) (F + 0x64)  = v;
    *(s32 *) (F + 0x128) = y + v;
    func_020bb920(o, F + 0x124);
}
