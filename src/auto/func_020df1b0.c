/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Ctx {
    u8 *p;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 y;
    s32 lim;
    u32 chunk;
    s32 stride;
    s32 f38;
    s32 f3c;
    s32 f40[2];
    s32 f48[2];
    s32 f50[2];
    u32 pitch;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 base;
} Ctx;

typedef struct Src {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
} Src;

typedef struct G {
    u8 pad[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    u8 pad2[0x28];
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8c;
} G;

extern G data_02143020;

void *func_02108108(void *dst, s32 val, u32 n);

Ctx func_020df1b0(s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, Src *src, u32 a7, s32 a8, u32 a9, u32 a10, u32 flags, void *buf) {
    Ctx c;
    s32 f;
    u32 mode;
    u32 fill;
    s32 t;
    u32 n;

    f       = flags;
    c.pitch = a4;
    c.f5c   = src->f08;
    c.f60   = src->f08;
    mode    = f & 0x70000000;
    c.f64   = src->f14;
    c.f68   = src->f20;
    c.f24   = a4;
    c.y     = a8;
    if (mode == 0x60000000) {
        c.y = c.y / 2;
        a10 >>= 1;
        c.f24 = a4 << 1;
        c.f5c = c.f5c << 1;
        c.f60 = c.f60 << 1;
        c.f64 = c.f64 << 1;
        c.f68 = c.f68 << 1;
    }
    c.lim  = c.y + a10;
    c.base = a1;
    c.p    = (u8 *) (a1 + (a3 * c.pitch + a2 * data_02143020.f80));
    if (mode == 0x20000000 || mode == 0x50000000) {
        c.f24 <<= 1;
    }
    if ((f & 0x800) == 0) {
        c.f04 = src->f04;
        c.f10 = src->f28;
    } else {
        c.f04 = src->f28;
        c.f10 = src->f04;
        t     = c.f5c;
        c.f5c = c.f60;
        c.f60 = t;
    }
    c.f04 = c.f04 + a7 + c.y * c.f5c;
    c.f10 = c.f10 + a7 + c.y * c.f60;
    fill  = f & 0x20000;
    if (fill != 0) {
        c.f68 = 0;
        c.f64 = 0;
    } else {
        if ((f & 0x10000) == 0) {
            c.f08 = src->f10;
            c.f0c = src->f1c;
        } else {
            c.f08 = src->f1c;
            c.f0c = src->f10;
            t     = c.f64;
            c.f64 = c.f68;
            c.f68 = t;
        }
        c.f08 = c.f08 + (a7 >> 1) + (c.y / 2) * c.f64;
        c.f0c = c.f0c + (a7 >> 1) + (c.y / 2) * c.f68;
    }
    c.stride = c.f24 - a9 * data_02143020.f8c;
    c.f38    = c.f5c - a9;
    c.f3c    = c.f60 - a9;
    if ((flags & 0xf) == 0xf) {
        u32 hp   = c.pitch >> 1;
        c.f14    = a5 * c.pitch + c.base;
        c.f18    = c.f14 + (a5 >> 1) * hp;
        c.f50[0] = c.f24 / 2;
        c.f50[1] = 0;
        c.f14 += (a3 >> 1) * hp + (a2 >> 1);
        c.f18 += (a3 >> 1) * hp + (a2 >> 1);
        c.f40[0] = -((a9 + 1) >> 1);
    } else {
        c.f40[0] = -(((a9 + (a7 & 1)) >> 1) + ((a7 + a9) & 1));
    }
    c.f40[1] = c.f64 + c.f40[0];
    c.f48[0] = c.f40[0];
    c.f48[1] = c.f68 + c.f40[0];
    if (mode == 0x40000000 || mode == 0x10000000) {
        c.stride += c.f24;
        c.f50[0] += c.pitch >> 1;
    }
    if (c.y & 1) {
        t                 = data_02143020.f40;
        data_02143020.f40 = data_02143020.f44;
        data_02143020.f44 = t;
        t                 = data_02143020.f48;
        data_02143020.f48 = data_02143020.f4c;
        data_02143020.f4c = t;
        t                 = data_02143020.f50;
        data_02143020.f50 = data_02143020.f54;
        data_02143020.f54 = t;
    }
    if (data_02143020.f88 != 0) {
        c.chunk = 0x200 >> data_02143020.f84;
        if (fill != 0) {
            goto clear;
        }
    } else if (fill != 0) {
        c.chunk = 0x100;
    clear:
        if (c.chunk > a9) {
            c.chunk = a9;
        }
        n = c.chunk;
        if (n > 0x100) {
            n = 0x100;
        }
        func_02108108(buf, 0x80, n);
    } else {
        c.chunk = -1;
    }
    return c;
}
