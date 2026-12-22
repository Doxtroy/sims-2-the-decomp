/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s64 func_020fbac8(void);
typedef struct Func02083e18Obj {
    u8 unk_00[0x64];
    s32 a[5];
} Func02083e18Obj;

typedef struct Func02083e18Fx {
    s32 v;
} Func02083e18Fx;

static inline void Func02083e18Init(Func02083e18Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02083e18Get(Func02083e18Fx b) {
    return b.v;
}

void func_02083ce0(u8 *arg0) {
    s32 r2, r1, r2b, r1b;
    Func02083e18Fx x;
    Func02083e18Fx y;
    s64 t;

    for (r2 = 0; r2 < 4; r2++) {
        arg0[r2 + 0xc] = 0;
    }
    for (r1 = 0; r1 < 5; r1++) {
        arg0[r1 + 0x4b] = 0;
        arg0[r1 + 0x50] = 0;
    }
    for (r2b = 0; r2b < 5; r2b++) {
        (arg0 + 0x2000)[r2b + 0x130] = 0;
    }
    t                      = func_020fbac8();
    *(s32 *) (arg0 + 0x1c) = (s32) t;
    *(s32 *) (arg0 + 0x20) = (s32) (t >> 32);
    for (r1b = 0; r1b < 5; r1b++) {
        ((Func02083e18Obj *) arg0)->a[r1b] = 0;
    }
    r2                       = 0;
    *(u32 *) (arg0 + 0x28)   = 0x80000000;
    *(u32 *) (arg0 + 0x24)   = 0x80000000;
    *(u32 *) (arg0 + 0x2150) = 0x80000000;
    *(s32 *) (arg0 + 8)      = r2;
    arg0[0x39]               = r2;
    arg0[0x3a]               = r2;
    *(s32 *) (arg0 + 0x5c)   = r2;
    *(s32 *) (arg0 + 0x60)   = r2;
    *(s32 *) (arg0 + 0x214c) = r2;
    arg0[0x2149]             = r2;
    arg0[0x2148]             = r2;
    Func02083e18Init(&x, 0x64000);
    *(s32 *) arg0 = Func02083e18Get(x);
    Func02083e18Init(&y, 0x64000);
    *(s32 *) (arg0 + 4) = Func02083e18Get(y);
}
