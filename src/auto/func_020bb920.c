/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_020f5e4c(s32);
s32 func_020f6118(s32, s32);

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

void func_020bb920(u8 *o, s32 *p) {
    u8 F[0xc0];
    s32 v;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 xx;
    s32 zz;
    s32 sum;
    s32 len;
    s32 a;
    s32 ry;
    s32 rz;
    s32 rx;
    s32 c;
    s32 b;

    v                   = p[0];
    *(s32 *) (F + 0x8)  = v;
    *(s32 *) (o + 0x7c) = v;
    v                   = p[1];
    *(s32 *) (F + 0xc)  = v;
    *(s32 *) (o + 0x80) = v;
    v                   = p[2];
    *(s32 *) (F + 0x10) = v;
    *(s32 *) (o + 0x84) = v;
    z                   = p[2];
    *(s32 *) (F + 0x20) = z;
    y                   = p[1];
    *(s32 *) (F + 0x24) = y;
    x                   = p[0];
    *(s32 *) (F + 0x28) = x;
    dx                  = *(s32 *) (o + 0x0) - x;
    *(s32 *) (F + 0x9c) = dx;
    dy                  = *(s32 *) (o + 0x4) - y;
    *(s32 *) (F + 0xa0) = dy;
    dz                  = *(s32 *) (o + 0x8) - z;
    xx                  = Mul(dx, dx);
    zz                  = Mul(dz, dz);
    sum                 = xx + zz;
    *(s32 *) (F + 0xa4) = dz;
    *(s32 *) (F + 0x94) = dz;
    *(s32 *) (F + 0x30) = dz;
    *(s32 *) (F + 0x1c) = zz;
    *(s32 *) (F + 0x34) = zz;
    *(s32 *) (F + 0x2c) = dx;
    *(s32 *) (F + 0x18) = sum;
    *(s32 *) (F + 0x38) = sum;
    len                 = func_020f5e4c(sum);
    *(s32 *) (F + 0x14) = len;
    *(s32 *) (F + 0x40) = len;
    v                   = *(s32 *) (F + 0xa0);
    *(s32 *) (F + 0x3c) = v;
    rx                  = -func_020f6118(v, len);
    c                   = 0;
    *(s32 *) (F + 0x0)  = rx;
    *(s32 *) (F + 0x4c) = rx;
    *(s32 *) (F + 0xa8) = rx;
    ry                  = *(s32 *) (o + 0x10);
    b                   = c;
    *(s32 *) (F + 0x50) = ry;
    *(s32 *) (F + 0xac) = ry;
    rz                  = *(s32 *) (o + 0x14);
    *(s32 *) (F + 0x54) = rz;
    *(s32 *) (F + 0xb0) = rz;
    v                   = *(s32 *) (o + 0xc);
    *(s32 *) (F + 0x64) = v;
    if (rx == v) {
        v                   = *(s32 *) (o + 0x10);
        *(s32 *) (F + 0x68) = v;
        if (ry == v) {
            b = 1;
        }
    }
    if (b != 0) {
        v                   = *(s32 *) (o + 0x14);
        *(s32 *) (F + 0x6c) = v;
        if (*(s32 *) (F + 0xb0) == v) {
            c = 1;
        }
    }
    if (c == 0) {
        v                   = *(s32 *) (F + 0xa8);
        *(s32 *) (F + 0x70) = v;
        *(s32 *) (o + 0xc)  = v;
        v                   = *(s32 *) (F + 0xac);
        *(s32 *) (F + 0x74) = v;
        *(s32 *) (o + 0x10) = v;
        v                   = *(s32 *) (F + 0xb0);
        *(s32 *) (F + 0x78) = v;
        *(s32 *) (o + 0x14) = v;
        *(u8 *) (o + 0x64)  = 1;
    }
    dz                  = *(s32 *) (F + 0x94);
    dx                  = *(s32 *) (F + 0x9c);
    *(s32 *) (F + 0x48) = dz;
    *(s32 *) (F + 0x44) = dx;
    a                   = func_020f6118(dx, dz);
    *(s32 *) (F + 0x4)  = a;
    rx                  = *(s32 *) (o + 0xc);
    c                   = 0;
    *(s32 *) (F + 0x98) = rx;
    *(s32 *) (F + 0x58) = rx;
    *(s32 *) (F + 0xb4) = rx;
    *(s32 *) (F + 0x5c) = a;
    *(s32 *) (F + 0xb8) = a;
    rz                  = *(s32 *) (o + 0x14);
    b                   = c;
    *(s32 *) (F + 0x60) = rz;
    *(s32 *) (F + 0xbc) = rz;
    *(s32 *) (F + 0x7c) = rx;
    if (*(s32 *) (F + 0xb4) == rx) {
        v                   = *(s32 *) (o + 0x10);
        *(s32 *) (F + 0x80) = v;
        if (a == v) {
            b = 1;
        }
    }
    if (b != 0) {
        v                   = *(s32 *) (o + 0x14);
        *(s32 *) (F + 0x84) = v;
        if (*(s32 *) (F + 0xbc) == v) {
            c = 1;
        }
    }
    if (c != 0) {
        return;
    }
    v                   = *(s32 *) (F + 0xb4);
    *(s32 *) (F + 0x88) = v;
    *(s32 *) (o + 0xc)  = v;
    v                   = *(s32 *) (F + 0xb8);
    *(s32 *) (F + 0x8c) = v;
    *(s32 *) (o + 0x10) = v;
    v                   = *(s32 *) (F + 0xbc);
    *(s32 *) (F + 0x90) = v;
    *(s32 *) (o + 0x14) = v;
    *(u8 *) (o + 0x64)  = 1;
}
