/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStream {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStream;

typedef struct Dec {
    u8 *cur;
    u8 *end;
    u8 pad8[8];
    u8 sym[16];
    u32 nbits;
    u8 *lut;
    u32 cntbits;
    u8 *buf;
} Dec;

void *func_02108108(void *dst, s32 c, u32 n);
extern u8 data_021288f4[];

void func_020e30dc(Dec *d, BitStream *bs) {
    u32 nb;
    u32 *p;
    u32 bits;
    u32 avail;
    u32 w;
    u32 prev;
    u8 *out;
    u8 *lut;
    u8 *sym;
    u32 e;
    u32 len;
    u32 v;
    u8 s;
    u32 cnt;
    u32 fill;
    u32 mask;

    if (d->cur != d->end) {
        return;
    }
    bits  = bs->bits;
    avail = bs->avail;
    p     = bs->p;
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
        d->cur = d->buf;
        d->end = d->buf + cnt;
        if (avail == 0) {
            avail = 31;
            w     = *p++;
            v     = w;
            bits  = w >> 1;
        } else {
            avail--;
            v = bits;
            bits >>= 1;
        }
        if ((v & 1) == 0) {
            sym  = d->sym;
            nb   = d->nbits;
            out  = d->buf;
            lut  = d->lut;
            prev = 0;
            if (cnt != 0) {
                mask = 0xFFFFFFFF >> (32 - nb);
                do {
                    if (avail >= nb) {
                        e = lut[bits & mask];
                        s = sym[e & 0xF];
                        bits >>= e >> 4;
                        avail -= e >> 4;
                    } else {
                        w   = *p;
                        e   = lut[mask & (bits | (w << avail))];
                        s   = sym[e & 0xF];
                        len = e >> 4;
                        if (avail >= len) {
                            bits >>= len;
                            avail -= len;
                        } else {
                            bits  = w >> (len - avail);
                            avail = avail + 32 - len;
                            p++;
                        }
                    }
                    if (s >= 12) {
                        s    = data_021288f4[s - 12];
                        fill = prev | (prev << 8);
                        fill = fill | (fill << 16);
                        cnt -= s;
                        if (((u32) out & 3) != 0) {
                            do {
                                *out++ = fill;
                            } while (--s != 0);
                            while (s >= 4) {
                                *(u32 *) out = fill;
                                out += 4;
                                s -= 4;
                            }
                            while (s != 0) {
                                *out++ = fill;
                                s--;
                            }
                        } else {
                            do {
                                *(u32 *) out = fill;
                                out += 4;
                            } while ((s -= 4) != 0);
                        }
                    } else {
                        prev   = s;
                        *out++ = s;
                        cnt--;
                    }
                } while (cnt != 0);
            }
        } else {
            if (avail < 4) {
                w     = *p;
                v     = (bits | (w << avail)) & 0xF;
                bits  = w >> (4 - avail);
                avail = avail + 32 - 4;
                p++;
            } else {
                v = bits & 0xF;
                bits >>= 4;
                avail -= 4;
            }
            func_02108108(d->buf, v, cnt);
        }
    } else {
        d->cur = d->buf + 4;
        d->end = d->buf;
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}
