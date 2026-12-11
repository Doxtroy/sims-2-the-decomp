/* compiler: 1.2/sp3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct Sub {
    u8 pad0[0x14];
    s32 idx;
    u8 arr[1][0x30];
} Sub;

typedef struct Sub2 {
    u8 pad0[0x6c];
    u32 rate;
} Sub2;

typedef struct Obj {
    u32 f0;
    u32 f4;
    u8 pad8[0x14 - 0x8];
    u32 f14;
    u32 f18;
    u8 pad1c[0x20 - 0x1c];
    u32 f20;
    u8 pad24[0xb8 - 0x24];
    Sub *b8;
    s32 bc;
    s32 c0;
    u8 padc4[0xd4 - 0xc4];
    u32 d4;
    u8 padd8[0xdc - 0xd8];
    s32 dc;
    u8 pade0[0xe8 - 0xe0];
    s32 e8;
    u8 padec[0xf0 - 0xec];
    u8 f0obj[0x100 - 0xf0];
    void (*cb)(void *);
    u8 pad104[0x114 - 0x104];
    s32 f114;
    u8 pad118[0x11c - 0x118];
    s32 f11c;
    u8 pad120[0x138 - 0x120];
    volatile u32 f138;
    u32 f13c;
    u8 pad140[0x23c - 0x140];
    u32 w;
    u32 h;
    u8 pad244[0x258 - 0x244];
    s32 f258;
    u8 pad25c[0x268 - 0x25c];
    u32 f268;
    s32 f26c;
    u32 f270;
    u8 pad274[0x2d0 - 0x274];
    u32 f2d0;
    u8 pad2d4[0x2e0 - 0x2d4];
    u32 f2e0;
    u32 f2e4;
    s32 f2e8;
    u8 pad2ec[0x2f0 - 0x2ec];
    Sub2 *f2f0;
    s32 f2f4;
    s32 f2f8;
    s32 f2fc;
    u8 pad300[0x324 - 0x300];
    u32 f324;
    u32 f328;
} Obj;

u32 func_020daf90(u32, u32, u32);
u32 func_020daf74(u32, u32, u32);
void func_020de9ac(u32, s32);
void func_020de414(Obj *);
u32 func_020daea8(void);
void func_020def50(s32, s32, s32, s32, s32, void *, u32, u32, u32, u32, u32);
void func_020dea10(s32, s32, s32, s32, s32, s32, s32, void *, u32, u32, u32, u32, u32);

s32 func_020dcdbc(Obj *o, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, u32 x, u32 y, u32 w, u32 h, u32 flags) {
    s32 ret = 0;
    if (o == NULL) {
        return 0;
    }
    if (a1 == 0) {
        return 0;
    }
    if (o->b8 == NULL) {
        return ret;
    }
    x = func_020daf90(x, o->w, o->f0);
    w = func_020daf90(w, o->w, o->f0);
    y = func_020daf90(y, o->h, o->f4);
    h = func_020daf90(h, o->h, o->f4);
    if (x >= o->w) {
        x = o->w;
    }
    if (y >= o->h) {
        y = o->h;
    }
    if (x + w > o->w) {
        w = o->w - x;
    }
    if (y + h > o->h) {
        h = o->h - y;
    }
    if (w == 0 || h == 0 || o->f2f8 != 0) {
        return o->f2f8;
    }
    o->f11c = 1;
    flags |= o->f20 & 0x70030000;
    if (*(s32 *) ((u8 *) o->b8 + 0x40) == 0) {
        flags &= ~0x800;
    }
    func_020de9ac(flags, *(s32 *) ((u8 *) o->b8 + 0x40) != 0);
    if (a2 < 0) {
        a1 += -a2 * (a3 - a5 - 1);
        a5 = 0;
    }
    if (o->f2e8 != 0 && o->f14 != 0 && o->dc == 0) {
        u32 now;
        u32 t;
        u32 d;
        u32 lat;
        func_020de414(o);
        now = func_020daea8();
        t   = func_020daf90((o->f258 - o->f26c) * 1000, o->f18, o->f14);
        t   = func_020daf74(t, o->f2f0->rate, 16);
        lat = o->f328;
        d   = now - (o->f268 + lat);
        if (d >= t) {
            if (d - t > o->f270) {
                o->f324++;
                if (o->f324 > 3) {
                    o->f324 = 0;
                } else if ((flags & 0x80000) || (o->f20 & 0x80000)) {
                    ret = 1;
                } else {
                    o->f2f8 = 1;
                    o->f2f4 = 1;
                    o->f2fc++;
                    o->f11c = 0;
                    return 1;
                }
                goto skip;
            }
            o->f324 = 0;
        }
        o->f2f4 = 0;
    }
skip:
    if (o->e8 == 0 && o->f114 == 0 && !(flags & 0x200000)) {
        u32 n = o->d4;
        if (n >= o->f138) {
            n = o->f138;
        }
        if (o->f13c < n * 3 >> 2) {
            o->cb(o->f0obj);
        }
    }
    o->f2d0 = flags;
    if ((flags & 0x80000000) || o->f2e0 < o->f2e4) {
        func_020def50(a1, a4, a5, a2, a3, o->b8->arr[o->b8->idx], x, y, w, h, flags);
    } else {
        func_020dea10(a1, a4, a5, a2, a3, o->bc, o->c0, o->b8->arr[o->b8->idx], x, y, w, h, flags);
    }
    o->f11c = 0;
    return ret;
}
