/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_0213d728;
extern s32 data_0213d748[3];
extern u8 data_021424d8[];
extern u8 data_0213d70c;
extern u32 data_0213d714;
extern s32 data_0213d730[3];
extern u32 data_0213d710;
extern s32 data_027e1130;
extern s32 data_0213d72c;
extern u32 data_0213d724;
extern s32 data_0213d720;
extern u32 data_0213d718;
extern s32 data_0213d71c;
extern void *data_0213f98c;
s32 func_020f5eb8(s32, s32);
s32 func_0204cbb4(s32, s32);
void func_01ffc084(s32 *, s32 *);
void func_01ffbf5c(s32 *, s32 *);
void func_01ffbe34(s32 *, s32 *);
void func_01ffc328(s32 *);
void func_020bc598(void *, s32, s32);

void func_0204ba60(u8 *o, s32 idx) {
    s32 f[0x148 / 4];
    u32 g;
    u8 *e;
    s32 t;
    s32 v;
    s32 lim;
    s32 a;
    s32 b;
    s32 c;
    s32 lo;
    s32 hi;
    s32 x;
    s32 m;
    s32 r;
    s32 *p;
    u8 *q;
    u16 rgb;

    g = data_0213d728;
    if ((g & 1) == 0) {
        data_0213d748[0] = 0;
        data_0213d748[1] = 0;
        data_0213d748[2] = 0;
        data_0213d728    = g | 1;
    }
    e = *(u8 **) (data_021424d8 + 8);
    if (e == 0) {
        t                   = 0x1000;
        f[0xc / 4]          = t;
        f[0x68 / 4]         = t;
        *(s32 *) (o + 0x34) = t;
    } else {
        t                   = ((*(u16 *) (e + 0x22) & 7) + 1) << 12;
        f[0x8 / 4]          = t;
        f[0xc0 / 4]         = t;
        t                   = func_020f5eb8(0x1f000, t);
        f[0x4 / 4]          = t;
        f[0x64 / 4]         = t;
        *(s32 *) (o + 0x34) = t;
    }
    switch (data_0213d70c) {
        default:
        case 0:
            t                = *(s32 *) (o + 0x34);
            f[0x10 / 4]      = t;
            f[0x6c / 4]      = t;
            v                = data_0213d748[0] + t;
            data_0213d748[0] = v;
            f[0x14 / 4]      = 0x1f000;
            lim              = f[0x14 / 4];
            f[0x70 / 4]      = lim;
            if (v >= lim) {
                f[0x18 / 4]      = lim;
                f[0x74 / 4]      = lim;
                data_0213d748[0] = lim;
                data_0213d70c++;
            }
            break;
        case 1:
            t                = *(s32 *) (o + 0x34);
            f[0x1c / 4]      = t;
            f[0x78 / 4]      = t;
            v                = data_0213d748[0] - t;
            data_0213d748[0] = v;
            f[0x20 / 4]      = 0;
            lim              = f[0x20 / 4];
            f[0x7c / 4]      = lim;
            if (v <= lim) {
                f[0x24 / 4]      = lim;
                f[0x80 / 4]      = lim;
                data_0213d748[0] = lim;
                data_0213d70c++;
            }
            break;
        case 2:
            t                = *(s32 *) (o + 0x34);
            f[0x28 / 4]      = t;
            f[0x84 / 4]      = t;
            v                = data_0213d748[1] + t;
            data_0213d748[1] = v;
            f[0x2c / 4]      = 0x1f000;
            lim              = f[0x2c / 4];
            f[0x88 / 4]      = lim;
            if (v >= lim) {
                f[0x30 / 4]      = lim;
                f[0x8c / 4]      = lim;
                data_0213d748[1] = lim;
                data_0213d70c++;
            }
            break;
        case 3:
            t                = *(s32 *) (o + 0x34);
            f[0x34 / 4]      = t;
            f[0x90 / 4]      = t;
            v                = data_0213d748[1] - t;
            data_0213d748[1] = v;
            f[0x38 / 4]      = 0;
            lim              = f[0x38 / 4];
            f[0x94 / 4]      = lim;
            if (v <= lim) {
                f[0x3c / 4]      = lim;
                f[0x98 / 4]      = lim;
                data_0213d748[1] = lim;
                data_0213d70c++;
            }
            break;
        case 4:
            t                = *(s32 *) (o + 0x34);
            f[0x40 / 4]      = t;
            f[0x9c / 4]      = t;
            v                = data_0213d748[2] + t;
            data_0213d748[2] = v;
            f[0x44 / 4]      = 0x1f000;
            lim              = f[0x44 / 4];
            f[0xa0 / 4]      = lim;
            if (v >= lim) {
                f[0x48 / 4]      = lim;
                f[0xa4 / 4]      = lim;
                data_0213d748[2] = lim;
                data_0213d70c++;
            }
            break;
        case 5:
            t                = *(s32 *) (o + 0x34);
            f[0x4c / 4]      = t;
            f[0xa8 / 4]      = t;
            v                = data_0213d748[2] - t;
            data_0213d748[2] = v;
            f[0x50 / 4]      = 0;
            lim              = f[0x50 / 4];
            f[0xac / 4]      = lim;
            if (v <= lim) {
                f[0x54 / 4]      = lim;
                f[0xb0 / 4]      = lim;
                data_0213d748[2] = lim;
                data_0213d70c    = 0;
            }
            break;
    }
    if ((data_0213d714 & 1) == 0) {
        a                = func_0204cbb4(-100, 100);
        b                = func_0204cbb4(-100, 100);
        c                = func_0204cbb4(-100, 100);
        data_0213d730[0] = c << 12;
        data_0213d730[1] = b << 12;
        data_0213d730[2] = a << 12;
        data_0213d714 |= 1;
    }
    if ((data_0213d710 & 1) == 0) {
        data_0213d72c = data_027e1130;
        data_0213d710 |= 1;
    }
    if ((data_0213d724 & 1) == 0) {
        data_0213d720 = data_027e1130;
        data_0213d724 |= 1;
    }
    if ((data_0213d718 & 1) == 0) {
        data_0213d71c = data_027e1130;
        data_0213d718 |= 1;
    }
    func_01ffc084(data_0213d730, &data_0213d72c);
    func_01ffbf5c(data_0213d730, &data_0213d720);
    func_01ffbe34(data_0213d730, &data_0213d71c);
    func_01ffc328(data_0213d730);

    lo           = -0x1000;
    f[0xcc / 4]  = lo;
    f[0xd0 / 4]  = 0xfff;
    x            = data_0213d730[0];
    f[0xf4 / 4]  = x;
    f[0xf8 / 4]  = lo;
    f[0x130 / 4] = lo;
    if (x < lo) {
        f[0xc8 / 4] = lo;
        p           = &f[0xc8 / 4];
    } else {
        f[0xc8 / 4] = x;
        p           = &f[0xc8 / 4];
    }
    hi           = f[0xd0 / 4];
    f[0x100 / 4] = hi;
    m            = *p;
    f[0xfc / 4]  = m;
    f[0x134 / 4] = hi;
    if (m < hi) {
        f[0xc4 / 4] = m;
        p           = &f[0xc4 / 4];
    } else {
        f[0xc4 / 4] = hi;
        p           = &f[0xc4 / 4];
    }
    r                = *p;
    f[0x58 / 4]      = r;
    f[0xb4 / 4]      = r;
    data_0213d730[0] = r;

    f[0xdc / 4]  = -0x1000;
    lo           = f[0xdc / 4];
    x            = data_0213d730[1];
    f[0xe0 / 4]  = 0xfff;
    f[0x108 / 4] = lo;
    f[0x104 / 4] = x;
    f[0x138 / 4] = lo;
    if (x < lo) {
        f[0xd8 / 4] = lo;
        p           = &f[0xd8 / 4];
    } else {
        f[0xd8 / 4] = x;
        p           = &f[0xd8 / 4];
    }
    hi           = f[0xe0 / 4];
    f[0x110 / 4] = hi;
    m            = *p;
    f[0x10c / 4] = m;
    f[0x13c / 4] = hi;
    if (m < hi) {
        f[0xd4 / 4] = m;
        p           = &f[0xd4 / 4];
    } else {
        f[0xd4 / 4] = hi;
        p           = &f[0xd4 / 4];
    }
    r                = *p;
    f[0x5c / 4]      = r;
    f[0xb8 / 4]      = r;
    data_0213d730[1] = r;

    f[0xec / 4]  = -0x1000;
    lo           = f[0xec / 4];
    x            = data_0213d730[2];
    f[0xf0 / 4]  = 0xfff;
    f[0x118 / 4] = lo;
    f[0x114 / 4] = x;
    f[0x140 / 4] = lo;
    if (x < lo) {
        f[0xe8 / 4] = lo;
        p           = &f[0xe8 / 4];
    } else {
        f[0xe8 / 4] = x;
        p           = &f[0xe8 / 4];
    }
    hi           = f[0xf0 / 4];
    f[0x120 / 4] = hi;
    m            = *p;
    f[0x11c / 4] = m;
    f[0x144 / 4] = hi;
    if (m < hi) {
        f[0xe4 / 4] = m;
        p           = &f[0xe4 / 4];
    } else {
        f[0xe4 / 4] = hi;
        p           = &f[0xe4 / 4];
    }
    r                = *p;
    f[0x60 / 4]      = r;
    f[0xbc / 4]      = r;
    data_0213d730[2] = r;

    *(u16 *) f = (data_0213d748[0] >> 12) | ((data_0213d748[1] >> 12) << 5) | ((data_0213d748[2] >> 12) << 10);
    func_020bc598(data_0213f98c, idx + 5, 1);
    rgb                  = *(volatile u16 *) f;
    q                    = (u8 *) data_0213f98c + idx * 16;
    *(u16 *) (q + 0x1cc) = rgb;
    v                    = data_0213d730[0];
    f[0x124 / 4]         = v;
    *(s32 *) (q + 0x1c0) = v;
    v                    = data_0213d730[1];
    f[0x128 / 4]         = v;
    *(s32 *) (q + 0x1c4) = v;
    v                    = data_0213d730[2];
    f[0x12c / 4]         = v;
    *(s32 *) (q + 0x1c8) = v;
}
