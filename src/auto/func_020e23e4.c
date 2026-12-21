/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStream {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStream;

typedef struct Dec {
    u16 *cur;
    u16 *end;
    u32 vbits;
    u32 sgn;
    u8 pad10[0x18];
    u32 cntbits;
    u16 *buf;
} Dec;

void func_020daf48(void *dst, u16 v, u32 size);

void func_020e23e4(Dec *d, BitStream *bs) {
    u32 cnt;
    u32 *p;
    u32 bits;
    u32 avail;
    u32 w;
    u32 nb;
    u16 *out;
    u32 n;
    u32 i;
    u32 dv;
    u32 v;
    u32 s;
    u32 mask;
    u32 k;

    if (d->cur != d->end) {
        return;
    }
    bits  = bs->bits;
    p     = bs->p;
    avail = bs->avail;
    if (avail < d->cntbits) {
        w     = *p;
        cnt   = (bits | (w << avail)) & (0xFFFFFFFF >> (32 - d->cntbits));
        bits  = w >> (d->cntbits - avail);
        avail = avail + 32 - d->cntbits;
        p++;
    } else {
        cnt = bits & (0xFFFFFFFF >> (32 - d->cntbits));
        bits >>= d->cntbits;
        avail -= d->cntbits;
    }
    if (cnt != 0) {
        out = d->buf;
        if (d->sgn != 0) {
            k = d->vbits - 1;
            if (avail < k) {
                w     = *p;
                v     = (bits | (w << avail)) & (0xFFFFFFFF >> (32 - k));
                bits  = w >> (k - avail);
                avail = avail + 32 - k;
                p++;
            } else {
                v = bits & (0xFFFFFFFF >> (32 - k));
                bits >>= k;
                avail -= k;
            }
            if (v != 0) {
                if (avail == 0) {
                    avail = 31;
                    w     = *p++;
                    s     = w;
                    bits  = w >> 1;
                } else {
                    s = bits;
                    bits >>= 1;
                    avail--;
                }
                if (s & 1) {
                    v = -v;
                }
            }
        } else {
            if (avail < d->vbits) {
                w     = *p;
                v     = (bits | (w << avail)) & (0xFFFFFFFF >> (32 - d->vbits));
                bits  = w >> (d->vbits - avail);
                avail = avail + 32 - d->vbits;
                p++;
            } else {
                v = bits & (0xFFFFFFFF >> (32 - d->vbits));
                bits >>= d->vbits;
                avail -= d->vbits;
            }
        }
        *out++ = v;
        d->cur = d->buf;
        d->end = d->buf + cnt;
        cnt--;
        if (cnt != 0) {
            do {
                n = cnt > 8 ? 8 : cnt;
                if (avail < 4) {
                    w     = *p;
                    nb    = (bits | (w << avail)) & 0xF;
                    bits  = w >> (4 - avail);
                    avail = avail + 32 - 4;
                    p++;
                } else {
                    nb = bits & 0xF;
                    bits >>= 4;
                    avail -= 4;
                }
                if (nb != 0) {
                    i = n;
                    while (i--) {
                        if (avail >= nb) {
                            dv = bits & (0xFFFFFFFF >> (32 - nb));
                            bits >>= nb;
                            avail -= nb;
                        } else {
                            w     = *p;
                            dv    = (0xFFFFFFFF >> (32 - nb)) & (bits | (w << avail));
                            bits  = w >> (nb - avail);
                            avail = avail + 32 - nb;
                            p++;
                        }
                        if (dv != 0) {
                            if (avail == 0) {
                                avail = 31;
                                w     = *p++;
                                s     = w;
                                bits  = w >> 1;
                            } else {
                                s = bits;
                                bits >>= 1;
                                avail--;
                            }
                            if (s & 1) {
                                dv = -dv;
                            }
                        }
                        v += dv;
                        *out++ = v;
                    }
                } else {
                    func_020daf48(out, (u16) v, n << 1);
                    out += n;
                }
                cnt -= n;
            } while (cnt != 0);
        }
    } else {
        d->cur = d->buf + 2;
        d->end = d->buf;
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}
