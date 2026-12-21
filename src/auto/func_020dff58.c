/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct BitStream {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStream;

extern u8 data_021387c8[];

void *func_02108108(void *dst, s32 c, u32 n);

void func_020dff58(u8 *obj, u32 n, BitStream *bs, s32 *tbl, u32 *bounds) {
    u32 idx;
    s32 *out;
    s32 val;
    u32 *p;
    u32 bits;
    u32 avail;
    s32 neg;
    u32 i;
    u32 cnt;
    u32 end;
    u32 v;
    u32 c;
    u32 w;
    u32 t;

    val   = 0;
    neg   = 0;
    idx   = 0;
    p     = bs->p;
    bits  = bs->bits;
    avail = bs->avail;
    while (bounds[idx] * 2 < 2) {
        val = tbl[idx];
        idx++;
        neg = -val;
    }
    out = (s32 *) (obj + 8);
    i   = 2;
    while (i < n) {
        if (avail == 0) {
            v     = *p++;
            avail = 31;
            bits  = v >> 1;
        } else {
            v = bits;
            bits >>= 1;
            avail--;
        }
        if (v & 1) {
            if (avail >= 4) {
                c = bits & 0xF;
                bits >>= 4;
                avail -= 4;
            } else {
                t     = *p;
                c     = (bits | (t << avail)) & 0xF;
                bits  = t >> (4 - avail);
                avail = avail + 32 - 4;
                p++;
            }
            end = i + data_021387c8[c] * 8;
        } else {
            end = i + 8;
        }
        if (end > n) {
            end = n;
        }
        if (avail >= 4) {
            w = bits & 0xF;
            bits >>= 4;
            avail -= 4;
        } else {
            t     = *p;
            w     = (bits | (t << avail)) & 0xF;
            bits  = t >> (4 - avail);
            avail = avail + 32 - 4;
            p++;
        }
        if (w == 0) {
            cnt = end - i;
            func_02108108(out, 0, cnt << 2);
            out += cnt;
            i = end;
            while (i > bounds[idx] * 2) {
                val = tbl[idx];
                idx++;
                neg = -val;
            }
        } else if (i < end) {
            do {
                if (i == bounds[idx] * 2) {
                    val = tbl[idx];
                    idx++;
                    neg = -val;
                }
                if (avail < w) {
                    t     = *p;
                    c     = (bits | (t << avail)) & (0xFFFFFFFF >> (32 - w));
                    bits  = t >> (w - avail);
                    avail = avail + 32 - w;
                    p++;
                } else {
                    c = bits & (0xFFFFFFFF >> (32 - w));
                    bits >>= w;
                    avail -= w;
                }
                if (c != 0) {
                    if (avail == 0) {
                        v     = *p++;
                        avail = 31;
                        bits  = v >> 1;
                    } else {
                        v = bits;
                        bits >>= 1;
                        avail--;
                    }
                    *out++ = (s32) (((s64) (s32) (c << 10) * (s64) ((v & 1) ? neg : val)) >> 10);
                } else {
                    *out++ = 0;
                }
                i++;
            } while (i < end);
        }
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}
