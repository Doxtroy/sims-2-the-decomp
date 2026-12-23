/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Ctx {
    u8 *p;
    s32 f04;
    u8 *f08;
    u8 *f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 y;
    s32 lim;
    u32 chunk;
    s32 stride;
    s32 f38;
    s32 f3c;
    s32 f40[2];
    s32 f48[2];
    s32 f50[2];
    u32 pitch;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 base;
} Ctx;

typedef struct G {
    u8 pad[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    u8 pad2[0x14];
    s32 (*f6c)(Ctx *, u32, s32);
    u8 *(*f70)(Ctx *, u8 *, u8 *, u8 *);
    u8 pad3[0x14];
    s32 f88;
    u32 f8c;
} G;

extern G data_02143020;

Ctx func_020df1b0(s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, void *src, u32 x, s32 y, u32 w, u32 h, u32 flags, void *buf);

void func_020dea10(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, u8 *msk, u32 mpitch, void *src, u32 x, u32 y, u32 w, u32 h,
                   u32 flags) {
    u8 buf1[512 + 16];
    u8 buf2[256 + 16];
    Ctx ctx;
    s32 madj[2];
    u32 half;
    u8 *b2;
    u32 sw;
    u32 sw_b;
    u32 half_b;
    u32 b16;
    u8 *saved;
    u32 last_b;
    u32 last;
    s32 t;
    u32 k;
    u8 *b1;
    u32 b8;
    u8 *mask;
    u32 n;
    s32 pos;
    u32 rem;

    if (data_02143020.f6c == NULL) {
        return;
    }
    if (w == 0) {
        return;
    }
    if (h == 0) {
        return;
    }
    b1      = (u8 *) (((u32) buf1 + 15) & ~15);
    b2      = (u8 *) (((u32) buf2 + 15) & ~15);
    ctx     = func_020df1b0(a0, a1, a2, a3, a4, src, x, y, w, h, flags, b2);
    mask    = msk + mpitch * (y >> 4) + (x >> 4);
    madj[0] = -((w + (x & 15) + 15) >> 4);
    madj[1] = mpitch + madj[0];
    sw      = (16 - (x & 15)) & 15;
    if (sw > w) {
        sw = w;
    }
    if ((flags & 15) == 15) {
        half = (sw + 1) >> 1;
    } else {
        half = ((sw + (x & 1)) >> 1) + ((x + sw) & 1);
    }
    sw_b   = sw * data_02143020.f8c;
    half_b = half * data_02143020.f8c;
    b16    = data_02143020.f8c * 16;
    b8     = data_02143020.f8c * 8;
    last   = (w - sw) & 15;
    if (last == 0) {
        last = 16;
    }
    last_b = last * data_02143020.f8c;
    for (; ctx.y < ctx.lim; ctx.y++) {
        saved   = NULL;
        rem     = w;
        pos     = x;
        ctx.f1c = ctx.f14;
        ctx.f20 = ctx.f18;
        n       = sw;
        if (sw != 0) {
            if (*mask++ == 0) {
                ctx.f14 += half_b;
                ctx.f18 += half_b;
                ctx.f04 += n;
                ctx.f10 += n;
                rem -= n;
                pos += n;
                ctx.f08 += half;
                ctx.f0c += half;
                n = 0;
                ctx.p += sw_b;
            } else {
                rem -= n;
                if (rem != 0) {
                    goto run;
                }
                goto draw;
            }
        }
        while (rem != 0) {
            while (*mask == 0) {
                mask++;
                if (rem <= 16) {
                    ctx.f04 += rem;
                    ctx.f10 += rem;
                    ctx.f08 += (rem + 1) >> 1;
                    ctx.f0c += (rem + 1) >> 1;
                    ctx.p += last_b;
                    goto next;
                }
                ctx.f04 += 16;
                ctx.f10 += 16;
                ctx.f08 += 8;
                ctx.f0c += 8;
                ctx.f14 += b8;
                ctx.f18 += b8;
                ctx.p += b16;
                rem -= 16;
                pos += 16;
            }
        run:
            while (*mask != 0) {
                mask++;
                if (rem <= 16) {
                    n += rem;
                    rem = 0;
                    break;
                }
                n += 16;
                rem -= 16;
            }
        draw:
            if (data_02143020.f88 != 0) {
                saved = ctx.p;
                ctx.p = b1;
            }
            while (n != 0) {
                if (flags & 0x20000) {
                    ctx.f08 = b2;
                    ctx.f0c = b2;
                }
                k = n <= ctx.chunk ? n : ctx.chunk;
                k -= data_02143020.f6c(&ctx, k, pos);
                n -= k;
                pos += k;
                if (data_02143020.f88 != 0) {
                    saved = data_02143020.f70(&ctx, saved, b1, ctx.p);
                    ctx.p = b1;
                }
            }
            if (data_02143020.f88 != 0) {
                ctx.p = saved;
            }
        }
    next:
        ctx.f04 += ctx.f38;
        ctx.f10 += ctx.f3c;
        ctx.f08 += ctx.f40[ctx.y & 1];
        ctx.f0c += ctx.f48[ctx.y & 1];
        ctx.f14 = ctx.f1c + ctx.f50[ctx.y & 1];
        ctx.f18 = ctx.f20 + ctx.f50[ctx.y & 1];
        ctx.p += ctx.stride;
        mask += madj[((ctx.y & 15) + 1) >> 4];
        t                 = data_02143020.f40;
        data_02143020.f40 = data_02143020.f44;
        data_02143020.f44 = t;
        t                 = data_02143020.f48;
        data_02143020.f48 = data_02143020.f4c;
        data_02143020.f4c = t;
        t                 = data_02143020.f50;
        data_02143020.f50 = data_02143020.f54;
        data_02143020.f54 = t;
    }
}
