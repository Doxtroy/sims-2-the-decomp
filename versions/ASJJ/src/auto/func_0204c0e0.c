/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void func_01ffc270(s32 *, s32 *);
extern void func_01ffc328(s32 *);
extern void func_020bc0cc(void *, s32, s32);
extern void *data_0213f4b4;

/* Light idx: direction toward tgt, clamped to [-1, 1), color faded by distance into RGB555. */
void func_0204c0e0(s32 *o, s32 idx, s32 *tgt) {
    s32 f[0x13c / 4];
    s32 z0;
    s32 y0;
    s32 x0;
    s32 d0;
    s32 d1;
    s32 d2;
    s32 lim;
    s32 lo;
    s32 hi;
    s32 x;
    s32 m;
    s32 r;
    s32 *p;
    s32 len;
    s32 len2;
    s32 inner;
    s32 range;
    s64 c0;
    s64 c1;
    s64 c2;
    s32 r0;
    s32 r1;
    s32 r2;
    s32 d;
    s32 t;
    s32 s;
    u8 *q;
    s32 v;
    u16 rgb;

    z0           = o[2];
    f[0xa0 / 4]  = z0;
    d2           = tgt[2] - z0;
    y0           = o[1];
    f[0xa4 / 4]  = y0;
    d1           = tgt[1] - y0;
    x0           = o[0];
    f[0xa8 / 4]  = x0;
    d0           = tgt[0] - x0;
    f[0x120 / 4] = d0;
    f[0x124 / 4] = d1;
    f[0x128 / 4] = d2;
    func_01ffc270(&f[1], &f[0x120 / 4]);
    lim         = o[6];
    len         = f[1];
    f[0x30 / 4] = lim;
    if (len >= lim) {
        return;
    }
    func_01ffc328(&f[0x120 / 4]);

    f[0x64 / 4] = -0x1000;
    lo          = f[0x64 / 4];
    x           = f[0x120 / 4];
    f[0x68 / 4] = 0xfff;
    f[0xac / 4] = x;
    f[0xb0 / 4] = lo;
    f[0xf4 / 4] = lo;
    if (x < lo) {
        f[0x60 / 4] = lo;
        p           = &f[0x60 / 4];
    } else {
        f[0x60 / 4] = x;
        p           = &f[0x60 / 4];
    }
    hi          = f[0x68 / 4];
    f[0xb8 / 4] = hi;
    m           = *p;
    f[0xb4 / 4] = m;
    f[0xf8 / 4] = hi;
    if (m < hi) {
        f[0x5c / 4] = m;
        p           = &f[0x5c / 4];
    } else {
        f[0x5c / 4] = hi;
        p           = &f[0x5c / 4];
    }
    r            = *p;
    f[0x8 / 4]   = r;
    f[0x34 / 4]  = r;
    f[0x120 / 4] = r;

    f[0x74 / 4] = -0x1000;
    lo          = f[0x74 / 4];
    x           = f[0x124 / 4];
    f[0x78 / 4] = 0xfff;
    f[0xbc / 4] = x;
    f[0xc0 / 4] = lo;
    f[0xfc / 4] = lo;
    if (x < lo) {
        f[0x70 / 4] = lo;
        p           = &f[0x70 / 4];
    } else {
        f[0x70 / 4] = x;
        p           = &f[0x70 / 4];
    }
    hi           = f[0x78 / 4];
    f[0xc8 / 4]  = hi;
    m            = *p;
    f[0xc4 / 4]  = m;
    f[0x100 / 4] = hi;
    if (m < hi) {
        f[0x6c / 4] = m;
        p           = &f[0x6c / 4];
    } else {
        f[0x6c / 4] = hi;
        p           = &f[0x6c / 4];
    }
    r            = *p;
    f[0xc / 4]   = r;
    f[0x38 / 4]  = r;
    f[0x124 / 4] = r;

    f[0x84 / 4]  = -0x1000;
    lo           = f[0x84 / 4];
    x            = f[0x128 / 4];
    f[0x88 / 4]  = 0xfff;
    f[0xcc / 4]  = x;
    f[0xd0 / 4]  = lo;
    f[0x104 / 4] = lo;
    if (x < lo) {
        f[0x80 / 4] = lo;
        p           = &f[0x80 / 4];
    } else {
        f[0x80 / 4] = x;
        p           = &f[0x80 / 4];
    }
    hi           = f[0x88 / 4];
    f[0xd8 / 4]  = hi;
    m            = *p;
    f[0xd4 / 4]  = m;
    f[0x108 / 4] = hi;
    if (m < hi) {
        f[0x7c / 4] = m;
        p           = &f[0x7c / 4];
    } else {
        f[0x7c / 4] = hi;
        p           = &f[0x7c / 4];
    }
    r            = *p;
    f[0x10 / 4]  = r;
    f[0x3c / 4]  = r;
    f[0x128 / 4] = r;

    c2           = o[5];
    c1           = o[4];
    c0           = o[3];
    inner        = o[7];
    range        = o[6];
    len          = f[1];
    f[0x11c / 4] = inner;
    f[0x40 / 4]  = inner;
    len2         = *(volatile s32 *) &f[1];
    if (len < inner) {
        r0          = o[3];
        f[0x8c / 4] = r0;
        r1          = o[4];
        f[0x90 / 4] = r1;
        r2          = o[5];
        f[0x94 / 4] = r2;
    } else {
        d            = len2 - inner;
        t            = (range - inner) - d;
        f[0xe0 / 4]  = inner;
        f[0xdc / 4]  = inner;
        f[0x14 / 4]  = d;
        f[0xe4 / 4]  = d;
        c2           = (c2 * t + 0x800) >> 12;
        c1           = (c1 * t + 0x800) >> 12;
        s            = o[9];
        f[0x118 / 4] = s;
        f[0x10c / 4] = s;
        f[0x110 / 4] = s;
        f[0x114 / 4] = s;
        c0           = (c0 * t + 0x800) >> 12;
        r0           = ((s64) (s32) c0 * s + 0x800) >> 12;
        r1           = ((s64) (s32) c1 * s + 0x800) >> 12;
        r2           = ((s64) (s32) c2 * s + 0x800) >> 12;
        f[0x12c / 4] = r0;
        f[0x130 / 4] = r1;
        f[0x134 / 4] = r2;
        f[0x98 / 4]  = r1;
        f[0x9c / 4]  = r2;
    }

    f[0x18 / 4] = 0x1f000;
    lim         = f[0x18 / 4];
    f[0x44 / 4] = lim;
    if (r0 >= lim) {
        r0          = lim;
        f[0x1c / 4] = lim;
        f[0x48 / 4] = lim;
    }
    f[0x20 / 4] = 0x1f000;
    lim         = f[0x20 / 4];
    f[0x4c / 4] = lim;
    if (r1 >= lim) {
        r1          = lim;
        f[0x24 / 4] = lim;
        f[0x50 / 4] = lim;
    }
    f[0x28 / 4] = 0x1f000;
    lim         = f[0x28 / 4];
    f[0x54 / 4] = lim;
    if (r2 >= lim) {
        r2          = lim;
        f[0x2c / 4] = lim;
        f[0x58 / 4] = lim;
    }
    *(u16 *) f = (r0 >> 12) | ((r1 >> 12) << 5) | ((r2 >> 12) << 10);
    func_020bc0cc(data_0213f4b4, idx + 5, 1);
    rgb                  = *(volatile u16 *) f;
    q                    = (u8 *) data_0213f4b4 + idx * 16;
    *(u16 *) (q + 0x1cc) = rgb;
    v                    = f[0x120 / 4];
    f[0xe8 / 4]          = v;
    *(s32 *) (q + 0x1c0) = v;
    v                    = f[0x124 / 4];
    f[0xec / 4]          = v;
    *(s32 *) (q + 0x1c4) = v;
    v                    = f[0x128 / 4];
    f[0xf0 / 4]          = v;
    *(s32 *) (q + 0x1c8) = v;
}
