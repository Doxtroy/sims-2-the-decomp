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
} G;

extern G data_02142ee0;

Ctx func_020df074(s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, void *src, u32 x, s32 y, u32 w, u32 h, u32 flags, void *buf);

void func_020dee14(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, void *src, u32 x, u32 y, u32 w, u32 h, u32 flags) {
    u8 buf1[512 + 16];
    u8 buf2[256 + 16];
    Ctx ctx;
    u8 *b2;
    u8 *b1;
    u32 rem;
    u32 n;
    s32 pos;
    s32 i;
    s32 t;
    u8 *saved;

    if (data_02142ee0.f6c == NULL) {
        return;
    }
    if (w == 0) {
        return;
    }
    if (h == 0) {
        return;
    }
    b1  = (u8 *) (((u32) buf1 + 15) & ~15);
    b2  = (u8 *) (((u32) buf2 + 15) & ~15);
    ctx = func_020df074(a0, a1, a2, a3, a4, src, x, y, w, h, flags, b2);
    for (; ctx.y < ctx.lim; ctx.y++) {
        ctx.f1c = ctx.f14;
        ctx.f20 = ctx.f18;
        saved   = NULL;
        rem     = w;
        pos     = x;
        if (data_02142ee0.f88 != 0) {
            saved = ctx.p;
            ctx.p = b1;
        }
        do {
            if (flags & 0x20000) {
                ctx.f08 = b2;
                ctx.f0c = b2;
            }
            n = rem <= ctx.chunk ? rem : ctx.chunk;
            n -= data_02142ee0.f6c(&ctx, n, pos);
            rem -= n;
            pos += n;
            if (data_02142ee0.f88 != 0) {
                saved = data_02142ee0.f70(&ctx, saved, b1, ctx.p);
                ctx.p = b1;
            }
        } while (rem != 0);
        if (data_02142ee0.f88 != 0) {
            ctx.p = saved;
        }
        ctx.f04 += ctx.f38;
        ctx.f10 += ctx.f3c;
        i = ctx.y & 1;
        ctx.f08 += ctx.f40[i];
        ctx.f0c += ctx.f48[i];
        ctx.f14 = ctx.f1c + ctx.f50[i];
        ctx.f18 = ctx.f20 + ctx.f50[i];
        ctx.p += ctx.stride;
        t                 = data_02142ee0.f40;
        data_02142ee0.f40 = data_02142ee0.f44;
        data_02142ee0.f44 = t;
        t                 = data_02142ee0.f48;
        data_02142ee0.f48 = data_02142ee0.f4c;
        data_02142ee0.f4c = t;
        t                 = data_02142ee0.f50;
        data_02142ee0.f50 = data_02142ee0.f54;
        data_02142ee0.f54 = t;
    }
}
