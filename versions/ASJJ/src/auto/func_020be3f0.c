/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
typedef struct {
    s32 x, y;
} V2;
typedef struct {
    s32 v;
} W;
extern V2 data_0213fc54[];
extern const u16 data_02127274[];

void func_020bf17c(u8 *, s32);
void func_020beca4(u8 *, V2 *);
void func_020c147c(void *, s32, s32);
u8 func_020bff20(u8 *, s32, s32, s32, s32);
void func_020be2d4(u8 *, s32, s32);
void func_02017378(u8 *, W, W, W, s32);
void func_02016700(u8 *, s32);
void func_0203f1ac(s32, s32, s32);
void func_0203f220(void *, s32, s32);

typedef struct {
    s32 a;
    u8 b4;
    u8 pad[3];
} Ent;

typedef struct {
    s32 base;
    u8 pad[0x10];
    u8 n;
    u8 pad2[7];
    s32 offs[1];
} Hdr;

static inline u8 *Data(Hdr *t) {
    return (u8 *) t->base + (s32) ((u8 *) (t->n * 4) + (s32) &t->offs[0]);
}
static inline Ent *Entry(u8 *p) {
    return &((Ent *) Data(*(Hdr **) (*(u8 **) (p + 0x128) + 0x140)))[*(s32 *) (p + 0x15c)];
}

void func_020be3f0(u8 *p) {
    volatile s32 fr[20];
    s32 flag;
    s32 a;
    s32 x;
    s32 y;
    s32 d0;
    s32 d1;
    u8 res;
    u8 v;
    u8 *o;
    s32 *src;
    u8 *e;
    s32 i;
    V2 *sp;
    V2 *dp;

    if (p[0x16d] == 0) {
        return;
    }
    if (p[0x16e] == 0) {
        return;
    }
    if (p[0x16f] == 0) {
        return;
    }
    flag = 0;
    if (p[0x16b] != 0 || (p[0x169] != 0 && p[0x16a] != 0 && p[0x16c] == 0)) {
        func_020bf17c(p, 1);
        flag = 1;
        if (p[0x169] != 0) {
            p[0x16a] = 0;
            *(u32 *) (*(u8 **) (p + 0x12c) + 4) &= ~1;
        }
    }
    if (flag == 0 && ((p[0x169] != 0 && p[0x16a] != 0) || (p[0x169] == 0 && p[0x16a] == 0))) {
        *(s32 *) (p + 0x14c) = *(s32 *) (p + 0x154);
        *(s32 *) (p + 0x150) = *(s32 *) (p + 0x158);
        *(s32 *) (p + 0x15c) = *(s32 *) (p + 0x160);
        o                    = *(u8 **) (p + 0x128);
        if (o[0x58] != 0) {
            src = (s32 *) (o + 0x50);
        } else {
            src = (s32 *) (o + 0x48);
        }
        x      = src[0];
        fr[18] = x;
        fr[0]  = x;
        y      = src[1];
        fr[19] = y;
        fr[1]  = y;
        func_020beca4(p, (V2 *) &fr[0]);
        *(u32 *) (p + 0xa4)                    = (*(u32 *) (p + 0xa4) & ~0xf000) | 0xa000;
        fr[6]                                  = 0;
        fr[9]                                  = 0;
        *(s32 *) (*(u8 **) (p + 0x128) + 0xa0) = 0;
        if (p[0x169] != 0) {
            func_020c147c(*(void **) (p + 0x128), *(u16 *) (p + 0xa), 1);
        }
        x                   = *(s32 *) (p + 0xe0);
        res                 = 0;
        fr[10]              = x;
        *(s32 *) (p + 0x50) = x;
        y                   = *(s32 *) (p + 0xe4);
        fr[11]              = y;
        *(s32 *) (p + 0x54) = y;
        *(u32 *) (p + 4) &= ~1;
        if (*(s32 *) (*(u8 **) (p + 0x130) + 0x30) == 0) {
            d1 = *(s32 *) (p + 0x10c);
            d0 = *(s32 *) (p + 0x108);
            if (d0 == d1) {
                res = 1;
            } else {
                x      = (*(s32 *) (p + 0x14c) + ((d0 << 1) >> 1) - ((d1 << 1) >> 1)) << 12;
                fr[7]  = x;
                fr[12] = x;
                y      = (*(s32 *) (p + 0x150) + ((d1 << 1) >> 1) - ((d0 << 1) >> 1)) << 12;
                fr[8]  = y;
                fr[13] = y;
                res    = func_020bff20(p, fr[12] >> 12, fr[13] >> 12, d1, d0);
            }
        }
        e = data_0213df5c + 0x4200;
        e = e + *(s32 *) (e + 0x2e0) * 0x58 + (*(u16 *) (p + 0xa) << 2);
        if (*(s32 *) (*(u8 **) (p + 0x130) + 0x30) == 0) {
            e[1] = *(s32 *) (p + 0x14c);
            e[2] = *(s32 *) (p + 0x150);
            e[3] = p[0x168];
        } else {
            p[0x168] = Entry(p)->b4;
            e[1]     = *(s32 *) (p + 0x15c);
            if (p[0x168] & 1) {
                v = *(s32 *) (p + 0x150);
            } else {
                v = *(s32 *) (p + 0x14c);
            }
            e[2] = v;
            e[3] = Entry(p)->b4;
            if (p[0x168] & 1) {
                func_020be2d4(p + 0x90, *(s32 *) (*(u8 **) (p + 0x130) + 0x24), *(s32 *) (*(u8 **) (p + 0x130) + 0x20));
            } else {
                func_020be2d4(p + 0x90, *(s32 *) (*(u8 **) (p + 0x130) + 0x20), *(s32 *) (*(u8 **) (p + 0x130) + 0x24));
            }
            {
                s32 r2 = *(s32 *) (p + 0x10c) << 15;
                fr[5]  = r2;
                fr[4]  = *(s32 *) (p + 0x108) << 15;
                fr[3]  = 0;
                fr[2]  = 0;
                func_02017378(p, *(W *) &fr[2], *(W *) &fr[3], *(W *) &fr[4], r2);
            }
        }
        o                            = *(u8 **) (p + 0x128);
        *(u8 **) (o + 0x11c)         = p;
        (*(u8 **) (o + 0x128))[0x94] = res;
    } else {
        if (p[0x169] == 0) {
            func_020c147c(*(void **) (p + 0x128), *(u16 *) (p + 0xa), 0);
        }
        if (flag) {
            func_02016700(p, *(s32 *) (p + 0x134));
        }
        sp                           = &data_0213fc54[*(u16 *) (p + 0xa)];
        x                            = sp->x;
        fr[14]                       = x;
        *(s32 *) (p + 0x50)          = x;
        y                            = sp->y;
        fr[15]                       = y;
        *(s32 *) (p + 0x54)          = y;
        *(u32 *) (p + 0x14)          = (*(u32 *) (p + 0x14) & ~0xc00) | 0x400;
        dp                           = (V2 *) (*(u8 **) (*(u8 **) (p + 0x128) + 0x124) + 0x50);
        x                            = *(s32 *) (p + 0x50);
        fr[16]                       = x;
        dp->x                        = x;
        y                            = *(s32 *) (p + 0x54);
        fr[17]                       = y;
        dp->y                        = y;
        (*(u8 **) (p + 0x128))[0x5a] = 1;
        func_0203f1ac(0x8a5, 0x80, 0x10);
    }
    {
        u8 *q;
        s32 j;
        p[0x16a]                     = 0;
        (*(u8 **) (p + 0x128))[0x59] = 0;
        q                            = *(u8 **) (p + 0x128);
        for (j = 0; j < (*(u8 **) (q + 0x140))[0x14]; j++) {
            *(u16 *) (q + (j + 3) * 2 + 0x28) = data_02127274[3];
        }
        func_0203f220(q + 0x28, 0xf0, 0x10);
    }
    o = *(u8 **) (p + 0x128);
    if (*(s32 *) (o + 0x5c) == 2) {
        *(s32 *) (o + 0x5c) = 1;
    }
}
