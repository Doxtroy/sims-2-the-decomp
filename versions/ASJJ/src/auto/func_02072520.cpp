/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

struct Obj {
    u8 pad[4];
    u16 x4, x6;
    u8 flags;
    u8 f9;
    s8 fa;
    u8 pad_b;
    s32 target;
    s32 disp;
    u8 pad14[4];
    u8 f18;
};

static inline A16 MakeA16(u16 x, u16 y) {
    A16 r;
    r.a = x;
    r.b = y;
    return r;
}

extern "C" {
void func_0203e270(s32, u16, u16, s32, s32, s32, A16, B8, s32);

void func_02072520(Obj *p) {
    s32 w;
    s32 v;
    s32 y;
    s32 v0;
    s32 n;

    y  = 14;
    w  = p->f18 * 2 + 2;
    v0 = p->disp >> 12;
    v  = v0;

    if (v0 <= 4) {
        B8 b;
        b.a = v0 + 5;
        b.b = 0x18;
        b.c = 1;
        b.d = 2;
        func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
        v = 0;
    } else {
        B8 b;
        b.a = 9;
        b.b = 0x18;
        b.c = 1;
        b.d = 2;
        func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
        v -= 4;
    }
    y--;
    n = v >> 3;
    if (n > 0) {
        B8 b;
        b.a = 8;
        b.b = 0x1a;
        b.c = 1;
        b.d = 2;
        for (; n > 0; n--) {
            func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
            y--;
        }
    }
    if (v0 >= w * 8 - 12) {
        if (w == 14) {
            B8 b;
            b.a = (v & 7) + 5;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
            return;
        } else {
            B8 b;
            b.a = v & 7;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
            y--;
        }
    } else {
        {
            B8 b;
            b.a = v & 7;
            b.b = 0x1a;
            b.c = 1;
            b.d = 2;
            func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
        }
        y--;
        v = (y - 1) - (14 - w);
        if (v > 0) {
            B8 b;
            b.a = 0;
            b.b = 0x1a;
            b.c = 1;
            b.d = 2;
            for (; v > 0; v--) {
                func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
                y--;
            }
        }
        if (w == 14) {
            B8 b;
            b.a = 5;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
            y--;
        } else {
            B8 b;
            b.a = 0;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
            y--;
        }
    }
    n = 13 - w;
    if (n > 0) {
        B8 b;
        b.a = 0;
        b.b = 0x1e;
        b.c = 1;
        b.d = 2;
        for (; n > 0; n--) {
            func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
            y--;
        }
    }
    {
        B8 b;
        b.a = 1;
        b.b = 0x1e;
        b.c = 1;
        b.d = 2;
        func_0203e270(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(32 - y, p->f9), b, 0x105);
    }
}
}
