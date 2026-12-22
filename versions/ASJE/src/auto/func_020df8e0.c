/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Dec {
    u32 n;
    s32 scale;
    u32 size;
    u32 size16;
    u32 ch;
    s32 buf4;
    s32 unk_18;
    u32 nbands;
    u32 *bands;
    s32 *buf1;
    s32 buf2;
    s32 buf3;
    u32 flags;
} Dec;

extern u32 data_021386f8[];

void func_020e3b20(void *p, u32 size);
Dec *func_020e3a70(u32 size);
void func_02107fcc(void *p, s32 v, u32 n);
s32 func_0210f1ac(u32 v);
s32 func_0210f41c(s32 v);
s32 func_0210f178(s32 v);
s32 func_0210ed3c(s32 a, s32 b);
s32 func_0210f23c(s32 a, s32 b);

Dec *func_020df8e0(u32 rate, u32 ch, u32 flags) {
    u32 *b0;
    s32 *b1;
    s32 b2;
    s32 b3;
    s32 b4;
    u32 i;
    u32 n;
    u32 n2;
    u32 half;
    u32 sz;
    u32 hrate;
    u32 mono;
    u32 j;
    Dec *d;

    if (rate >= 44100) {
        n = 0x800;
    } else if (rate >= 22050) {
        n = 0x400;
    } else {
        n = 0x200;
    }
    mono = flags & 1;
    n2   = n * ch;
    sz   = n2 * 2;
    if (mono == 0) {
        rate = rate * ch;
        n    = n2;
        ch   = 1;
    }
    half  = n >> 1;
    hrate = (rate + 1) >> 1;
    for (i = 0; i < 25; i++) {
        if (data_021386f8[i] >= hrate) {
            break;
        }
    }
    func_020e3b20(&b0, (i + 1) * 4);
    func_020e3b20(&b1, (func_0210f178(func_0210f41c(func_0210f1ac(half))) + 2) * 4);
    if (mono != 0) {
        func_020e3b20(&b2, n * 20 / 4);
    } else {
        func_020e3b20(&b2, half * 4 - 1);
    }
    func_020e3b20(&b3, sz / 2);
    func_020e3b20(&b4, sz);
    d = func_020e3a70(0x34);
    if (d == 0) {
        return 0;
    }
    func_02107fcc(d, 0, 0x34);
    d->bands  = b0;
    d->buf1   = b1;
    d->buf2   = b2;
    d->buf3   = b3;
    d->buf4   = b4;
    d->flags  = flags;
    d->ch     = ch;
    d->nbands = i;
    d->n      = n;
    d->size   = sz;
    d->size16 = sz / 16;
    d->scale  = func_0210f178(func_0210f23c(0x4B800000, func_0210ed3c(0x40000000, func_0210f41c(func_0210f1ac(n)))));
    for (j = 0; j < i; j++) {
        d->bands[j] = half * data_021386f8[j] / hrate;
        if (d->bands[j] == 0) {
            d->bands[j] = 1;
        }
    }
    d->bands[j] = half;
    d->buf1[0]  = 0;
    d->unk_18   = 1;
    return d;
}
