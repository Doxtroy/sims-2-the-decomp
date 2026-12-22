/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct BitStream {
    u32 bits;
    u32 *p;
    u32 avail;
    u32 *start;
} BitStream;

extern s32 *data_02142f70;
extern s32 data_0213875c[];

s32 *func_020de7a8(s32 size);
s32 func_020e0244(s32 v);
s32 func_0210f23c(s32 a, s32 b);
s32 func_0210f178(s32 a);
void func_020dfe1c(s32 *obj, u32 n, BitStream *bs, s32 *tbl, u32 *bounds);
void func_020ea1cc(s32 n, s32 dir, s32 *buf, s32 a, s32 b);
void func_020ea3c8(s32 n, s32 dir, s32 *buf, s32 a, s32 b);
void func_020e012c(s32 dst, s32 *buf, s32 a, s32 n);
void func_020e00b0(s32 dst, s32 *buf, s32 a, s32 n);

u32 func_020dfae8(s32 n, s32 a1, u32 count, u32 flags, s32 a4, s32 a5, s32 a6, u32 *src, u32 m, u32 *bounds) {
    BitStream bs;
    s32 tbl[26];
    s32 *w;
    u32 k;
    u32 i;
    u32 odd;
    u32 v;
    u32 t;

    if (data_02142f70 == 0) {
        data_02142f70 = func_020de7a8(0x4000);
    }
    bs.start = src;
    bs.p     = src;
    bs.avail = 0;
    bs.bits  = 0;
    odd      = flags & 1;
    if (odd) {
        if (bs.avail >= 2) {
            bs.bits >>= 2;
            bs.avail -= 2;
        } else {
            t        = *bs.p;
            bs.bits  = t >> (2 - bs.avail);
            bs.avail = bs.avail + 32 - 2;
            bs.p++;
        }
    }
    w = data_02142f70;
    for (k = 0; k < count; k++) {
        if (bs.avail < 29) {
            t        = *bs.p;
            v        = (bs.bits | (t << bs.avail)) & 0x1FFFFFFF;
            bs.bits  = t >> (29 - bs.avail);
            bs.avail = bs.avail + 32 - 29;
            bs.p++;
        } else {
            bs.avail -= 29;
            v = bs.bits & 0x1FFFFFFF;
            bs.bits >>= 29;
        }
        w[0] = func_0210f178(func_0210f23c(0x44800000, func_020e0244(v)));
        if (bs.avail < 29) {
            t        = *bs.p;
            v        = (bs.bits | (t << bs.avail)) & 0x1FFFFFFF;
            bs.bits  = t >> (29 - bs.avail);
            bs.avail = bs.avail + 32 - 29;
            bs.p++;
        } else {
            bs.avail -= 29;
            v = bs.bits & 0x1FFFFFFF;
            bs.bits >>= 29;
        }
        w[1] = func_0210f178(func_0210f23c(0x44800000, func_020e0244(v)));
        for (i = 0; i < m; i++) {
            if (bs.avail < 8) {
                t        = *bs.p;
                v        = (bs.bits | (t << bs.avail)) & 0xFF;
                bs.bits  = t >> (8 - bs.avail);
                bs.avail = bs.avail + 32 - 8;
                bs.p++;
            } else {
                bs.avail -= 8;
                v = bs.bits & 0xFF;
                bs.bits >>= 8;
            }
            tbl[i] = data_0213875c[v > 95 ? 95 : v];
        }
        func_020dfe1c(w, n, &bs, tbl, bounds);
        if (odd) {
            func_020ea1cc(n, 1, w, a4, a5);
        } else {
            func_020ea3c8(n, -1, w, a4, a5);
        }
        w += n;
    }
    if (count == 1) {
        func_020e012c(a6, data_02142f70, a1, n);
    } else {
        func_020e00b0(a6, data_02142f70, a1, n);
    }
    bs.avail = 0;
    return (u32) (((u8 *) bs.p - (u8 *) bs.start) * 8 - bs.avail) >> 3;
}
