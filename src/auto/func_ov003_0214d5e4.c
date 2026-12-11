/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

s32 func_0200e944(s32);
s32 func_ov003_0214a50c(void *, s32, u8 *, s32, s32, s32);
void func_ov003_0214a448(void *, u16);

typedef struct {
    u8 x;
    u8 y;
} P2;
typedef struct {
    P2 p[4];
} T8;
typedef struct FuncOv003_0214d5e4Fx {
    s32 v;
} FuncOv003_0214d5e4Fx;

static inline void FuncOv003_0214d5e4Init(FuncOv003_0214d5e4Fx *p, s32 v) {
    p->v = v;
}

static inline s32 FuncOv003_0214d5e4Get(FuncOv003_0214d5e4Fx b) {
    return b.v;
}

s32 func_ov003_0214d5e4(u8 *arg0, s32 arg1) {
    s32 r5 = 0;
    T8 loc = *(T8 *) &data_ov003_02150b24;
    FuncOv003_0214d5e4Fx a;
    FuncOv003_0214d5e4Fx b;
    FuncOv003_0214d5e4Fx c;
    FuncOv003_0214d5e4Fx d;
    s32 r4;
    s32 e;
    u8 *p4;

    if (arg1 != 0) {
        p4 = *(u8 **) (arg0 + 4);
        e  = func_0200e944(*(s32 *) (p4 + *(u16 *) (p4 + 0x76) * 4 + 0x48));
        FuncOv003_0214d5e4Init(&a, loc.p[e].x << 12);
        *(s32 *) (*(u8 **) (*(u8 **) (arg0 + 8)) + 0x50) = FuncOv003_0214d5e4Get(a);
        p4                                               = *(u8 **) (arg0 + 4);
        e                                                = func_0200e944(*(s32 *) (p4 + *(u16 *) (p4 + 0x76) * 4 + 0x48));
        FuncOv003_0214d5e4Init(&b, loc.p[e].y << 12);
        *(s32 *) (*(u8 **) (*(u8 **) (arg0 + 8)) + 0x54) = FuncOv003_0214d5e4Get(b);
        return 1;
    }

    r4 = func_ov003_0214a50c(*(u8 **) (arg0 + 4), 4, (u8 *) &loc, 0x12, 0x24, 1);
    if (r4 != -1) {
        p4 = *(u8 **) (arg0 + 4);
        if (r4 != func_0200e944(*(s32 *) (p4 + *(u16 *) (p4 + 0x76) * 4 + 0x48))) {
            func_ov003_0214a448(*(u8 **) (arg0 + 4), (u16) r4);
            r5 = 1;
            FuncOv003_0214d5e4Init(&c, loc.p[r4].x << 12);
            *(s32 *) (*(u8 **) (*(u8 **) (arg0 + 8)) + 0x50) = FuncOv003_0214d5e4Get(c);
            FuncOv003_0214d5e4Init(&d, loc.p[r4].y << 12);
            *(s32 *) (*(u8 **) (*(u8 **) (arg0 + 8)) + 0x54) = FuncOv003_0214d5e4Get(d);
        }
    }
    return r5;
}
