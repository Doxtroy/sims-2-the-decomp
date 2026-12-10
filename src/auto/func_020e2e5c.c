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

typedef struct Ctx {
    u8 sym[16][16];
    u32 nbits[16];
    u8 *lut[16];
    u32 state;
} Ctx;

void *func_02108108(void *dst, s32 c, u32 n);

void func_020e2e5c(Dec *d, BitStream *bs, Ctx *ctx) {
    s32 cnt;
    u32 *p;
    u32 bits;
    u32 avail;
    u32 st;
    u32 nb;
    u8 *out;
    u8 *lut;
    u8 *sym;
    u32 e;
    u32 len;
    u32 v;
    u32 w;
    u32 lo;
    u32 mask;
    s32 x;

    if (d->cur != d->end) {
        return;
    }
    avail = bs->avail;
    bits  = bs->bits;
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
        nb     = d->nbits;
        out    = d->buf;
        lut    = d->lut;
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
        st = ctx->state;
        if (v & 1) {
            cnt = -20 - cnt;
        }
        sym  = d->sym;
        mask = 0xFFFFFFFF >> (32 - nb);
        do {
            cnt--;
            if (avail >= ctx->nbits[st]) {
                e  = ctx->lut[st][bits & (0xFFFFFFFF >> (32 - ctx->nbits[st]))];
                st = ctx->sym[st][e & 0xF];
                bits >>= e >> 4;
                avail -= e >> 4;
            } else {
                w   = *p;
                e   = ctx->lut[st][(bits | (w << avail)) & (0xFFFFFFFF >> (32 - ctx->nbits[st]))];
                st  = ctx->sym[st][e & 0xF];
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
            if (avail >= nb) {
                e  = lut[bits & mask];
                lo = sym[e & 0xF];
                bits >>= e >> 4;
                avail -= e >> 4;
            } else {
                w   = *p;
                e   = lut[mask & (bits | (w << avail))];
                lo  = sym[e & 0xF];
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
            v = lo | (st << 4);
            if (v & 0x80) {
                x = -(s8) (v & 0x7F);
            } else {
                x = v & 0x7F;
            }
            *out++ = x + 0x80;
        } while (cnt > 0);
        if (cnt < -22) {
            func_02108108(d->buf, d->buf[0], -(cnt + 21));
        }
        ctx->state = st;
    } else {
        d->cur = d->buf + 4;
        d->end = d->buf;
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}
