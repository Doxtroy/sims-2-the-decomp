/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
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
    s32 f2c;
} Buf;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u32 cur;
    s32 f18;
    Buf buf[2];
} Dec;

u8 *func_020e05dc(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *p, s32 a5, s32 p1, s32 p2, s32 k, s32 a6, u32 flags, u32 *res);

u32 func_020e03c8(Dec *d, s32 p1, s32 p2, u8 *p, s32 a5, s32 a6, u32 flags, u32 flags2) {
    u32 old;
    u32 nxt;
    u32 cur;
    u32 res;
    u8 *q;

    old = d->cur;
    nxt = old ^ 1;
    if (d->buf[nxt].f00 != 0) {
        d->cur = nxt;
    }
    cur = d->cur;
    res = 0;
    if (flags2 & 0x100000) {
        if (flags & 0x100000) {
            func_020e05dc(d->buf[cur].f24, d->buf[old].f24, d->f4, d->f8, d->buf[old].f28, p + 4, a5, p1, p2, 1, a6, flags,
                          &res);
        }
        p += *(s32 *) p;
    }
    res = 0;
    if (!(flags & 0x8000)) {
        p += 4;
    }
    q = func_020e05dc(d->buf[cur].f00, d->buf[old].f00, d->f4, d->f8, d->buf[old].f04, p, a5, p1, p2, 1, a6, flags, &res);
    if (!(flags & 0x8000)) {
        q = p + ((s32 *) p)[-1] - 4;
    }
    res >>= 2;
    if (!(flags & 0x20000)) {
        q = func_020e05dc(d->buf[cur].f0c, d->buf[old].f0c, d->fc, d->f10, d->buf[old].f10, q, a5, p1, p2, 2, a6, flags, &res);
        res = 0;
        func_020e05dc(d->buf[cur].f18, d->buf[old].f18, d->fc, d->f10, d->buf[old].f1c, q, a5, p1, p2, 2, a6, flags, &res);
    }
    return res;
}
