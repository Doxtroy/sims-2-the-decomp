/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStream {
    u32 bits;
    u32 *p;
    u32 avail;
    u32 *start;
} BitStream;

/* one stream of decoded symbols: cur is consumed by the block loop, the readers refill it once per row */
typedef struct Bundle {
    u8 *cur;
    u8 pad4[0x2C];
} Bundle;

typedef struct SBundle {
    s8 *cur;
    u8 pad4[0x2C];
} SBundle;

typedef struct WBundle {
    u16 *cur;
    u8 pad4[0x2C];
} WBundle;

typedef struct Ctx {
    u8 sym[16][16];
    u32 nbits[16];
    u8 *lut[16];
    u32 state;
} Ctx;

typedef struct Pair {
    u32 a;
    u32 b;
} Pair;

typedef union Block {
    u8 b[64];
    u16 h[32];
    Pair p[8];
} Block;

extern u8 data_0212ad20[][64];
extern u32 data_021287dc[];
extern u32 data_021287bc[];
extern u32 data_021289d0[];
extern u32 data_02128a90[];

void func_020e39b0(void *buf, void *b, u32 minCount, u32 width, u32 bits, u32 perBlock, u32 isSigned);
void func_020e3258(void *b, BitStream *bs);
void func_020e31ec(Bundle *b, BitStream *bs, Ctx *ctx);
void func_020e2fa0(Bundle *b, BitStream *bs);
void func_020e275c(Bundle *b, BitStream *bs);
void func_020e2554(SBundle *b, BitStream *bs);
void func_020e22a8(WBundle *b, BitStream *bs);
void func_020e290c(Bundle *b, BitStream *bs);
void func_020e2d20(Bundle *b, BitStream *bs, Ctx *ctx);
void func_020e2abc(Bundle *b, BitStream *bs, Ctx *ctx);
void func_020eba2c(u16 *coef, BitStream *bs);
void func_020ea8e0(u8 *out, s32 pitch, u16 *in, u32 qi);
/* second entry point, 0x10 bytes into func_020ea8e0 (.L_020eaa2c in symbols.txt) */
void lbl_020ea8f0(u8 *out, s32 pitch, u16 *in, u32 qi);
void func_020eafdc(u8 *out, s32 pitch, BitStream *bs, u32 count, u8 *ref, s32 refPitch);
void func_020ea530(u8 *out, s32 pitch, u16 *in, u32 qi, u8 *ref, s32 refPitch);

/* decode one plane, 8x8 block by block: 10 block types read from 9 symbol streams */
u32 *func_020e04a0(u8 *dst, u8 *prev, u32 width, u32 height, s32 pitch, u32 *data, s32 unused, u8 *done, u32 maskPitch,
                   s32 step, void **bufs, u32 flags, u32 *res) {
    u32 x;
    u32 y;
    s32 adjust;
    u8 *mask;
    u32 mx;
    u32 skipped;
    void (*readColors)(Bundle *, BitStream *, Ctx *);
    Bundle types;
    Bundle subtypes;
    Bundle colors;
    Bundle patterns;
    SBundle xpos;
    SBundle ypos;
    WBundle intra;
    WBundle inter;
    Bundle runs;
    Block tmp;
    BitStream bs;
    Ctx ctx;
    u16 coef[64];
    u8 *d;
    u8 *ra;
    u8 *rb;
    u8 *sa;
    u8 *sb;
    u8 *s;
    u8 *ref;
    u32 w;
    u32 n;
    u32 c;
    u32 c0;
    u32 c1;
    u32 v;

    mx         = 0;
    skipped    = 0;
    bs.avail   = 0;
    bs.bits    = 0;
    bs.start   = data;
    bs.p       = data;
    adjust     = pitch * 8 - width;
    mask       = done;
    readColors = (flags & 0x8000) ? func_020e2d20 : func_020e2abc;
    func_020e39b0(bufs[0], &types, 0x200, width, 4, 1, 0);
    func_020e39b0(bufs[1], &subtypes, 0x200, width >> 1, 4, 1, 0);
    func_020e39b0(bufs[2], &colors, 0x200, width, 8, 64, 0);
    func_020e39b0(bufs[3], &patterns, 0x200, width, 8, 8, 0);
    func_020e39b0(bufs[4], &xpos, 0x200, width, 5, 1, 1);
    func_020e39b0(bufs[5], &ypos, 0x200, width, 5, 1, 1);
    func_020e39b0(bufs[6], &intra, 0x200, width, 11, 1, 0);
    func_020e39b0(bufs[7], &inter, 0x200, width, 11, 1, 1);
    func_020e39b0(bufs[8], &runs, 0x200, width, 4, 48, 0);
    func_020e3258(&types, &bs);
    func_020e3258(&subtypes, &bs);
    func_020e31ec(&colors, &bs, &ctx);
    func_020e3258(&patterns, &bs);
    func_020e3258(&xpos, &bs);
    func_020e3258(&ypos, &bs);
    func_020e3258(&runs, &bs);
    for (y = 0; y < height; y += 8) {
        func_020e2fa0(&types, &bs);
        func_020e2fa0(&subtypes, &bs);
        readColors(&colors, &bs, &ctx);
        func_020e275c(&patterns, &bs);
        func_020e2554(&xpos, &bs);
        func_020e2554(&ypos, &bs);
        func_020e22a8(&intra, &bs);
        func_020e22a8(&inter, &bs);
        func_020e290c(&runs, &bs);
        for (x = width; x != 0; x -= 8) {
            switch (*types.cur++) {
                case 0:
                    rb            = dst + pitch;
                    sb            = prev + pitch;
                    *(Pair *) dst = *(Pair *) prev;
                    ra            = rb + pitch;
                    sa            = sb + pitch;
                    *(Pair *) rb  = *(Pair *) sb;
                    rb            = ra + pitch;
                    sb            = sa + pitch;
                    *(Pair *) ra  = *(Pair *) sa;
                    ra            = rb + pitch;
                    sa            = sb + pitch;
                    *(Pair *) rb  = *(Pair *) sb;
                    rb            = ra + pitch;
                    sb            = sa + pitch;
                    *(Pair *) ra  = *(Pair *) sa;
                    ra            = rb + pitch;
                    sa            = sb + pitch;
                    *(Pair *) rb  = *(Pair *) sb;
                    rb            = ra + pitch;
                    sb            = sa + pitch;
                    *(Pair *) ra  = *(Pair *) sa;
                    *(Pair *) rb  = *(Pair *) sb;
                    if (mask[mx >> 1] == 0) {
                        skipped++;
                    }
                    break;
                case 1:
                    if (((y >> 3) & 1) == 0) {
                        switch (*subtypes.cur++) {
                            case 3: {
                                u16 *src16;
                                u32 w;
                                u32 s;
                                u32 c;
                                u32 n;
                                s32 i;
                                u8 *scan;
                                u32 *p;
                                u8 *d1;
                                u32 bits;
                                u32 avail;
                                u8 *d0;
                                s32 j;
                                u32 v;

                                bits  = bs.bits;
                                avail = bs.avail;
                                p     = bs.p;
                                if (avail < 4) {
                                    w     = *p;
                                    n     = (bits | (w << avail)) & 0xF;
                                    bits  = w >> (4 - avail);
                                    avail = avail + 32 - 4;
                                    p++;
                                } else {
                                    n = bits & 0xF;
                                    bits >>= 4;
                                    avail -= 4;
                                }
                                scan = data_0212ad20[n];
                                i    = 0;
                                do {
                                    if (avail == 0) {
                                        w     = *p++;
                                        avail = 31;
                                        s     = w;
                                        bits  = w >> 1;
                                    } else {
                                        s = bits;
                                        bits >>= 1;
                                        avail--;
                                    }
                                    if (s & 1) {
                                        c = *colors.cur++;
                                        n = *runs.cur++ + 1;
                                        while (n--) {
                                            tmp.b[scan[i++]] = c;
                                        }
                                    } else {
                                        n = *runs.cur++ + 1;
                                        while (n--) {
                                            tmp.b[scan[i++]] = *colors.cur++;
                                        }
                                    }
                                } while (i < 63);
                                if (i == 63) {
                                    tmp.b[scan[63]] = *colors.cur++;
                                }
                                d0    = dst;
                                d1    = dst + pitch;
                                src16 = tmp.h;
                                for (j = 0; j < 8; j++) {
                                    c               = src16[0];
                                    v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                    ((u32 *) d0)[0] = v;
                                    ((u32 *) d1)[0] = v;
                                    c               = src16[1];
                                    v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                    ((u32 *) d0)[1] = v;
                                    ((u32 *) d1)[1] = v;
                                    c               = src16[2];
                                    v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                    ((u32 *) d0)[2] = v;
                                    ((u32 *) d1)[2] = v;
                                    c               = src16[3];
                                    v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                    ((u32 *) d0)[3] = v;
                                    ((u32 *) d1)[3] = v;
                                    src16 += 4;
                                    d0 = d1 + pitch;
                                    d1 = d0 + pitch;
                                }
                                bs.p     = p;
                                bs.bits  = bits;
                                bs.avail = avail;
                            } break;
                            case 5:
                                coef[0] = *intra.cur;
                                intra.cur++;
                                func_020eba2c(coef, &bs);
                                if (bs.avail < 4) {
                                    w       = *bs.p;
                                    n       = (bs.bits | (w << bs.avail)) & 0xF;
                                    bs.bits = w >> (4 - bs.avail);
                                    bs.p++;
                                    bs.avail = bs.avail + 32 - 4;
                                } else {
                                    bs.avail -= 4;
                                    n = bs.bits & 0xF;
                                    bs.bits >>= 4;
                                }
                                func_020ea8e0(dst, pitch, coef, n);
                                break;
                            case 6: {
                                u32 c;
                                u32 k;
                                u8 *d1;
                                u32 v;
                                u8 *d0;

                                c = *colors.cur++;
                                c |= c << 8;
                                v               = c | (c << 16);
                                d0              = dst;
                                d1              = dst + pitch;
                                ((u32 *) d0)[0] = v;
                                ((u32 *) d0)[1] = v;
                                ((u32 *) d0)[2] = v;
                                ((u32 *) d0)[3] = v;
                                for (k = 0; k < 7; k++) {
                                    ((u32 *) d1)[0] = v;
                                    ((u32 *) d1)[1] = v;
                                    ((u32 *) d1)[2] = v;
                                    ((u32 *) d1)[3] = v;
                                    d0              = d1 + pitch;
                                    d1              = d0 + pitch;
                                    ((u32 *) d0)[0] = v;
                                    ((u32 *) d0)[1] = v;
                                    ((u32 *) d0)[2] = v;
                                    ((u32 *) d0)[3] = v;
                                }
                                ((u32 *) d1)[0] = v;
                                ((u32 *) d1)[1] = v;
                                ((u32 *) d1)[2] = v;
                                ((u32 *) d1)[3] = v;
                            } break;
                            case 8: {
                                u32 k;
                                u32 c0;
                                u32 c1;
                                u8 *d0;
                                u8 *d1;
                                u32 c;
                                u32 v;

                                c0 = *colors.cur++;
                                c1 = *colors.cur++;
                                c0 |= c0 << 8;
                                c0 |= c0 << 16;
                                c1 |= c1 << 8;
                                c1 |= c1 << 16;
                                d0 = dst;
                                d1 = dst + pitch;
                                for (k = 0; k < 8; k++) {
                                    c               = *patterns.cur++;
                                    v               = (c0 & data_021287dc[c & 3]) | (c1 & data_021287bc[c & 3]);
                                    ((u32 *) d0)[0] = v;
                                    ((u32 *) d1)[0] = v;
                                    v               = (c0 & data_021287dc[(c >> 2) & 3]) | (c1 & data_021287bc[(c >> 2) & 3]);
                                    ((u32 *) d0)[1] = v;
                                    ((u32 *) d1)[1] = v;
                                    v               = (c0 & data_021287dc[(c >> 4) & 3]) | (c1 & data_021287bc[(c >> 4) & 3]);
                                    ((u32 *) d0)[2] = v;
                                    ((u32 *) d1)[2] = v;
                                    v               = (c0 & data_021287dc[c >> 6]) | (c1 & data_021287bc[c >> 6]);
                                    ((u32 *) d0)[3] = v;
                                    ((u32 *) d1)[3] = v;
                                    d0              = d1 + pitch;
                                    d1              = d0 + pitch;
                                }
                            } break;
                            case 9: {
                                u32 c;
                                u32 c0;
                                u32 c1;
                                u32 v;
                                u8 *d0;
                                u8 *d1;
                                u32 k;

                                d0 = dst;
                                d1 = dst + pitch;
                                if ((u32) colors.cur & 3) {
                                    for (k = 0; k < 8; k++) {
                                        c0              = colors.cur[0];
                                        c1              = colors.cur[1];
                                        v               = (c1 << 24) | (c1 << 16) | (c0 << 8) | c0;
                                        ((u32 *) d0)[0] = v;
                                        ((u32 *) d1)[0] = v;
                                        c0              = colors.cur[2];
                                        c1              = colors.cur[3];
                                        v               = (c1 << 24) | (c1 << 16) | (c0 << 8) | c0;
                                        ((u32 *) d0)[1] = v;
                                        ((u32 *) d1)[1] = v;
                                        c0              = colors.cur[4];
                                        c1              = colors.cur[5];
                                        v               = (c1 << 24) | (c1 << 16) | (c0 << 8) | c0;
                                        ((u32 *) d0)[2] = v;
                                        ((u32 *) d1)[2] = v;
                                        c0              = colors.cur[6];
                                        c1              = colors.cur[7];
                                        v               = (c1 << 24) | (c1 << 16) | (c0 << 8) | c0;
                                        ((u32 *) d0)[3] = v;
                                        ((u32 *) d1)[3] = v;
                                        colors.cur += 8;
                                        d0 += pitch * 2;
                                        d1 += pitch * 2;
                                    }
                                } else {
                                    for (k = 0; k < 8; k++) {
                                        c               = ((u16 *) colors.cur)[0];
                                        v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                        ((u32 *) d0)[0] = v;
                                        ((u32 *) d1)[0] = v;
                                        c               = ((u16 *) colors.cur)[1];
                                        v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                        ((u32 *) d0)[1] = v;
                                        ((u32 *) d1)[1] = v;
                                        c               = ((u16 *) colors.cur)[2];
                                        v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                        ((u32 *) d0)[2] = v;
                                        ((u32 *) d1)[2] = v;
                                        c               = ((u16 *) colors.cur)[3];
                                        v               = ((c << 16) & 0xFF000000) | ((c & 0xFF) | (c << 8));
                                        ((u32 *) d0)[3] = v;
                                        ((u32 *) d1)[3] = v;
                                        colors.cur += 8;
                                        d0 += pitch * 2;
                                        d1 += pitch * 2;
                                    }
                                }
                            } break;
                        }
                    }
                    mask[mx >> 1] = 1;
                    dst += 8;
                    prev += 8;
                    x -= 8;
                    mx += step;
                    mask[mx >> 1] = 1;
                    break;
                case 2:
                    mask[mx >> 1] = 1;
                    ref           = prev + pitch * *ypos.cur++ + *xpos.cur++;
                    d             = dst + pitch;
                    s             = ref + pitch;
                    if ((((u32) dst | (u32) ref) & 7) == 0) {
                        *(Pair *) dst = *(Pair *) ref;
                        ra            = d + pitch;
                        sa            = s + pitch;
                        *(Pair *) d   = *(Pair *) s;
                        rb            = ra + pitch;
                        sb            = sa + pitch;
                        *(Pair *) ra  = *(Pair *) sa;
                        ra            = rb + pitch;
                        sa            = sb + pitch;
                        *(Pair *) rb  = *(Pair *) sb;
                        rb            = ra + pitch;
                        sb            = sa + pitch;
                        *(Pair *) ra  = *(Pair *) sa;
                        ra            = rb + pitch;
                        sa            = sb + pitch;
                        *(Pair *) rb  = *(Pair *) sb;
                        rb            = ra + pitch;
                        sb            = sa + pitch;
                        *(Pair *) ra  = *(Pair *) sa;
                        *(Pair *) rb  = *(Pair *) sb;
                    } else if ((((u32) dst | (u32) ref) & 3) == 0) {
                        ((u32 *) dst)[0] = ((u32 *) ref)[0];
                        ((u32 *) dst)[1] = ((u32 *) ref)[1];
                        ra               = d + pitch;
                        sa               = s + pitch;
                        ((u32 *) d)[0]   = ((u32 *) s)[0];
                        ((u32 *) d)[1]   = ((u32 *) s)[1];
                        rb               = ra + pitch;
                        sb               = sa + pitch;
                        ((u32 *) ra)[0]  = ((u32 *) sa)[0];
                        ((u32 *) ra)[1]  = ((u32 *) sa)[1];
                        ra               = rb + pitch;
                        sa               = sb + pitch;
                        ((u32 *) rb)[0]  = ((u32 *) sb)[0];
                        ((u32 *) rb)[1]  = ((u32 *) sb)[1];
                        rb               = ra + pitch;
                        sb               = sa + pitch;
                        ((u32 *) ra)[0]  = ((u32 *) sa)[0];
                        ((u32 *) ra)[1]  = ((u32 *) sa)[1];
                        ra               = rb + pitch;
                        sa               = sb + pitch;
                        ((u32 *) rb)[0]  = ((u32 *) sb)[0];
                        ((u32 *) rb)[1]  = ((u32 *) sb)[1];
                        rb               = ra + pitch;
                        sb               = sa + pitch;
                        ((u32 *) ra)[0]  = ((u32 *) sa)[0];
                        ((u32 *) ra)[1]  = ((u32 *) sa)[1];
                        ((u32 *) rb)[0]  = ((u32 *) sb)[0];
                        ((u32 *) rb)[1]  = ((u32 *) sb)[1];
                    } else {
                        dst[0] = ref[0];
                        dst[1] = ref[1];
                        dst[2] = ref[2];
                        dst[3] = ref[3];
                        dst[4] = ref[4];
                        dst[5] = ref[5];
                        dst[6] = ref[6];
                        dst[7] = ref[7];
                        ra     = d + pitch;
                        sa     = s + pitch;
                        d[0]   = s[0];
                        d[1]   = s[1];
                        d[2]   = s[2];
                        d[3]   = s[3];
                        d[4]   = s[4];
                        d[5]   = s[5];
                        d[6]   = s[6];
                        d[7]   = s[7];
                        rb     = ra + pitch;
                        sb     = sa + pitch;
                        ra[0]  = sa[0];
                        ra[1]  = sa[1];
                        ra[2]  = sa[2];
                        ra[3]  = sa[3];
                        ra[4]  = sa[4];
                        ra[5]  = sa[5];
                        ra[6]  = sa[6];
                        ra[7]  = sa[7];
                        ra     = rb + pitch;
                        sa     = sb + pitch;
                        rb[0]  = sb[0];
                        rb[1]  = sb[1];
                        rb[2]  = sb[2];
                        rb[3]  = sb[3];
                        rb[4]  = sb[4];
                        rb[5]  = sb[5];
                        rb[6]  = sb[6];
                        rb[7]  = sb[7];
                        rb     = ra + pitch;
                        sb     = sa + pitch;
                        ra[0]  = sa[0];
                        ra[1]  = sa[1];
                        ra[2]  = sa[2];
                        ra[3]  = sa[3];
                        ra[4]  = sa[4];
                        ra[5]  = sa[5];
                        ra[6]  = sa[6];
                        ra[7]  = sa[7];
                        ra     = rb + pitch;
                        sa     = sb + pitch;
                        rb[0]  = sb[0];
                        rb[1]  = sb[1];
                        rb[2]  = sb[2];
                        rb[3]  = sb[3];
                        rb[4]  = sb[4];
                        rb[5]  = sb[5];
                        rb[6]  = sb[6];
                        rb[7]  = sb[7];
                        rb     = ra + pitch;
                        sb     = sa + pitch;
                        ra[0]  = sa[0];
                        ra[1]  = sa[1];
                        ra[2]  = sa[2];
                        ra[3]  = sa[3];
                        ra[4]  = sa[4];
                        ra[5]  = sa[5];
                        ra[6]  = sa[6];
                        ra[7]  = sa[7];
                        rb[0]  = sb[0];
                        rb[1]  = sb[1];
                        rb[2]  = sb[2];
                        rb[3]  = sb[3];
                        rb[4]  = sb[4];
                        rb[5]  = sb[5];
                        rb[6]  = sb[6];
                        rb[7]  = sb[7];
                    }
                    break;
                case 3: {
                    s32 i;
                    u8 *scan;
                    u32 *p;
                    u32 bits;
                    u32 avail;
                    u32 w;
                    u32 s;
                    u32 n;
                    u32 c;

                    avail = bs.avail;
                    bits  = bs.bits;
                    p     = bs.p;
                    if (avail < 4) {
                        w     = *p;
                        n     = (bits | (w << avail)) & 0xF;
                        bits  = w >> (4 - avail);
                        avail = avail + 32 - 4;
                        p++;
                    } else {
                        n = bits & 0xF;
                        bits >>= 4;
                        avail -= 4;
                    }
                    scan          = data_0212ad20[n];
                    mask[mx >> 1] = 1;
                    i             = 0;
                    do {
                        if (avail == 0) {
                            w     = *p++;
                            avail = 31;
                            s     = w;
                            bits  = w >> 1;
                        } else {
                            s = bits;
                            bits >>= 1;
                            avail--;
                        }
                        if (s & 1) {
                            c = *colors.cur++;
                            n = *runs.cur++ + 1;
                            while (n--) {
                                tmp.b[scan[i++]] = c;
                            }
                        } else {
                            n = *runs.cur++ + 1;
                            while (n--) {
                                tmp.b[scan[i++]] = *colors.cur++;
                            }
                        }
                    } while (i < 63);
                    if (i == 63) {
                        tmp.b[scan[63]] = *colors.cur++;
                    }
                    rb            = dst + pitch;
                    *(Pair *) dst = tmp.p[0];
                    ra            = rb + pitch;
                    *(Pair *) rb  = tmp.p[1];
                    rb            = ra + pitch;
                    *(Pair *) ra  = tmp.p[2];
                    ra            = rb + pitch;
                    *(Pair *) rb  = tmp.p[3];
                    rb            = ra + pitch;
                    *(Pair *) ra  = tmp.p[4];
                    ra            = rb + pitch;
                    *(Pair *) rb  = tmp.p[5];
                    rb            = ra + pitch;
                    *(Pair *) ra  = tmp.p[6];
                    *(Pair *) rb  = tmp.p[7];
                    bs.p          = p;
                    bs.bits       = bits;
                    bs.avail      = avail;
                } break;
                case 4:
                    mask[mx >> 1] = 1;
                    ref           = prev + pitch * *ypos.cur++ + *xpos.cur++;
                    if (bs.avail < 7) {
                        w       = *bs.p;
                        n       = (bs.bits | (w << bs.avail)) & 0x7F;
                        bs.bits = w >> (7 - bs.avail);
                        bs.p++;
                        bs.avail = bs.avail + 32 - 7;
                    } else {
                        bs.avail -= 7;
                        n = bs.bits & 0x7F;
                        bs.bits >>= 7;
                    }
                    func_020eafdc(dst, pitch, &bs, n, ref, pitch);
                    break;
                case 5:
                    mask[mx >> 1] = 1;
                    coef[0]       = *intra.cur;
                    intra.cur++;
                    func_020eba2c(coef, &bs);
                    if (bs.avail < 4) {
                        w       = *bs.p;
                        n       = (bs.bits | (w << bs.avail)) & 0xF;
                        bs.bits = w >> (4 - bs.avail);
                        bs.p++;
                        bs.avail = bs.avail + 32 - 4;
                    } else {
                        bs.avail -= 4;
                        n = bs.bits & 0xF;
                        bs.bits >>= 4;
                    }
                    lbl_020ea8f0(dst, pitch, coef, n);
                    break;
                case 6:
                    c = *colors.cur++;
                    c |= c << 8;
                    v              = c | (c << 16);
                    mask[mx >> 1]  = 1;
                    d              = dst;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    d += pitch;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    d += pitch;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    d += pitch;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    d += pitch;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    d += pitch;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    d += pitch;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    d += pitch;
                    ((u32 *) d)[0] = v;
                    ((u32 *) d)[1] = v;
                    break;
                case 7:
                    mask[mx >> 1] = 1;
                    ref           = prev + pitch * *ypos.cur++ + *xpos.cur++;
                    coef[0]       = *inter.cur;
                    inter.cur++;
                    func_020eba2c(coef, &bs);
                    if (bs.avail < 4) {
                        w       = *bs.p;
                        n       = (bs.bits | (w << bs.avail)) & 0xF;
                        bs.bits = w >> (4 - bs.avail);
                        bs.p++;
                        bs.avail = bs.avail + 32 - 4;
                    } else {
                        bs.avail -= 4;
                        n = bs.bits & 0xF;
                        bs.bits >>= 4;
                    }
                    func_020ea530(dst, pitch, coef, n, ref, pitch);
                    break;
                case 8:
                    c0 = *colors.cur++;
                    c1 = *colors.cur++;
                    c0 |= c0 << 8;
                    c0 |= c0 << 16;
                    c1 |= c1 << 8;
                    c1 |= c1 << 16;
                    mask[mx >> 1]    = 1;
                    rb               = dst + pitch;
                    c                = *patterns.cur++;
                    ((u32 *) dst)[0] = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) dst)[1] = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    ra               = rb + pitch;
                    c                = *patterns.cur++;
                    ((u32 *) rb)[0]  = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) rb)[1]  = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    rb               = ra + pitch;
                    c                = *patterns.cur++;
                    ((u32 *) ra)[0]  = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) ra)[1]  = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    ra               = rb + pitch;
                    c                = *patterns.cur++;
                    ((u32 *) rb)[0]  = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) rb)[1]  = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    rb               = ra + pitch;
                    c                = *patterns.cur++;
                    ((u32 *) ra)[0]  = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) ra)[1]  = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    ra               = rb + pitch;
                    c                = *patterns.cur++;
                    ((u32 *) rb)[0]  = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) rb)[1]  = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    rb               = ra + pitch;
                    c                = *patterns.cur++;
                    ((u32 *) ra)[0]  = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) ra)[1]  = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    c                = *patterns.cur++;
                    ((u32 *) rb)[0]  = (c0 & data_021289d0[c & 0xF]) | (c1 & data_02128a90[c & 0xF]);
                    ((u32 *) rb)[1]  = (c0 & data_021289d0[c >> 4]) | (c1 & data_02128a90[c >> 4]);
                    break;
                case 9:
                    mask[mx >> 1] = 1;
                    d             = dst + pitch;
                    if ((((u32) dst | (u32) colors.cur) & 7) == 0) {
                        *(Pair *) dst = ((Pair *) colors.cur)[0];
                        ra            = d + pitch;
                        *(Pair *) d   = ((Pair *) colors.cur)[1];
                        rb            = ra + pitch;
                        *(Pair *) ra  = ((Pair *) colors.cur)[2];
                        ra            = rb + pitch;
                        *(Pair *) rb  = ((Pair *) colors.cur)[3];
                        rb            = ra + pitch;
                        *(Pair *) ra  = ((Pair *) colors.cur)[4];
                        ra            = rb + pitch;
                        *(Pair *) rb  = ((Pair *) colors.cur)[5];
                        rb            = ra + pitch;
                        *(Pair *) ra  = ((Pair *) colors.cur)[6];
                        *(Pair *) rb  = ((Pair *) colors.cur)[7];
                    } else if ((((u32) dst | (u32) colors.cur) & 3) == 0) {
                        ((u32 *) dst)[0] = ((u32 *) colors.cur)[0];
                        ((u32 *) dst)[1] = ((u32 *) colors.cur)[1];
                        ra               = d + pitch;
                        ((u32 *) d)[0]   = ((u32 *) colors.cur)[2];
                        ((u32 *) d)[1]   = ((u32 *) colors.cur)[3];
                        rb               = ra + pitch;
                        ((u32 *) ra)[0]  = ((u32 *) colors.cur)[4];
                        ((u32 *) ra)[1]  = ((u32 *) colors.cur)[5];
                        ra               = rb + pitch;
                        ((u32 *) rb)[0]  = ((u32 *) colors.cur)[6];
                        ((u32 *) rb)[1]  = ((u32 *) colors.cur)[7];
                        rb               = ra + pitch;
                        ((u32 *) ra)[0]  = ((u32 *) colors.cur)[8];
                        ((u32 *) ra)[1]  = ((u32 *) colors.cur)[9];
                        ra               = rb + pitch;
                        ((u32 *) rb)[0]  = ((u32 *) colors.cur)[10];
                        ((u32 *) rb)[1]  = ((u32 *) colors.cur)[11];
                        rb               = ra + pitch;
                        ((u32 *) ra)[0]  = ((u32 *) colors.cur)[12];
                        ((u32 *) ra)[1]  = ((u32 *) colors.cur)[13];
                        ((u32 *) rb)[0]  = ((u32 *) colors.cur)[14];
                        ((u32 *) rb)[1]  = ((u32 *) colors.cur)[15];
                    } else {
                        dst[0] = colors.cur[0];
                        dst[1] = colors.cur[1];
                        dst[2] = colors.cur[2];
                        dst[3] = colors.cur[3];
                        dst[4] = colors.cur[4];
                        dst[5] = colors.cur[5];
                        dst[6] = colors.cur[6];
                        dst[7] = colors.cur[7];
                        ra     = d + pitch;
                        d[0]   = colors.cur[8];
                        d[1]   = colors.cur[9];
                        d[2]   = colors.cur[10];
                        d[3]   = colors.cur[11];
                        d[4]   = colors.cur[12];
                        d[5]   = colors.cur[13];
                        d[6]   = colors.cur[14];
                        d[7]   = colors.cur[15];
                        rb     = ra + pitch;
                        ra[0]  = colors.cur[16];
                        ra[1]  = colors.cur[17];
                        ra[2]  = colors.cur[18];
                        ra[3]  = colors.cur[19];
                        ra[4]  = colors.cur[20];
                        ra[5]  = colors.cur[21];
                        ra[6]  = colors.cur[22];
                        ra[7]  = colors.cur[23];
                        ra     = rb + pitch;
                        rb[0]  = colors.cur[24];
                        rb[1]  = colors.cur[25];
                        rb[2]  = colors.cur[26];
                        rb[3]  = colors.cur[27];
                        rb[4]  = colors.cur[28];
                        rb[5]  = colors.cur[29];
                        rb[6]  = colors.cur[30];
                        rb[7]  = colors.cur[31];
                        rb     = ra + pitch;
                        ra[0]  = colors.cur[32];
                        ra[1]  = colors.cur[33];
                        ra[2]  = colors.cur[34];
                        ra[3]  = colors.cur[35];
                        ra[4]  = colors.cur[36];
                        ra[5]  = colors.cur[37];
                        ra[6]  = colors.cur[38];
                        ra[7]  = colors.cur[39];
                        ra     = rb + pitch;
                        rb[0]  = colors.cur[40];
                        rb[1]  = colors.cur[41];
                        rb[2]  = colors.cur[42];
                        rb[3]  = colors.cur[43];
                        rb[4]  = colors.cur[44];
                        rb[5]  = colors.cur[45];
                        rb[6]  = colors.cur[46];
                        rb[7]  = colors.cur[47];
                        rb     = ra + pitch;
                        ra[0]  = colors.cur[48];
                        ra[1]  = colors.cur[49];
                        ra[2]  = colors.cur[50];
                        ra[3]  = colors.cur[51];
                        ra[4]  = colors.cur[52];
                        ra[5]  = colors.cur[53];
                        ra[6]  = colors.cur[54];
                        ra[7]  = colors.cur[55];
                        rb[0]  = colors.cur[56];
                        rb[1]  = colors.cur[57];
                        rb[2]  = colors.cur[58];
                        rb[3]  = colors.cur[59];
                        rb[4]  = colors.cur[60];
                        rb[5]  = colors.cur[61];
                        rb[6]  = colors.cur[62];
                        rb[7]  = colors.cur[63];
                    }
                    colors.cur += 64;
                    break;
            }
            mx += step;
            dst += 8;
            prev += 8;
        }
        if (step == 1) {
            if (y & 8) {
                mask += (s32) maskPitch;
            }
        } else {
            mask += (s32) maskPitch;
        }
        mx = 0;
        dst += adjust;
        prev += adjust;
    }
    *res     = skipped;
    bs.avail = 0;
    return bs.p;
}
