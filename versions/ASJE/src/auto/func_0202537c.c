/* compiler: 1.2/sp2p3 */
/* func_0202537c: the first call (flag 0x54 clear) computes a rotated offset position; later calls only refresh */
#include "m2c.h"

typedef struct {
    s32 v;
} Fx;

typedef struct {
    s32 a, b, c;
} T78;

extern void func_0202693c(void *);
extern s32 func_0204cb3c(s32, s32);
extern u8 *func_020187bc(u8 *, s32, s32);
extern void func_01ffabc8(u8 *, s32, s32);
extern void func_020117e8(void *, s32, void *, void *);
extern void func_0201a49c(void *);
extern void func_01ffbf5c(void *, void *);
extern void func_02018acc(void *);
extern void func_0201d0ac(void *);
extern void func_020b0590(void *, Fx, s32);

extern u8 *data_0213e440;
extern s32 data_027e1118;

void func_0202537c(u8 *arg0) {
    u8 F[0x148];
    T78 *p;
    T78 *q;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 w;

    func_0202693c(F + 0xFC);
    *(u16 *) (F + 0x12C) = 0;
    *(u16 *) (F + 0x12E) = 1;
    *(u16 *) (F + 0x118) = func_0204cb3c(0x3C, 0x78);
    if (*(u8 *) (arg0 + 0x54) == 0) {
        *(u8 **) (arg0 + 0x44) = *(u8 **) (func_020187bc(*(u8 **) (data_0213e440 + 0xF8) + 0xE0, 0xD, 0) + 0x10);
        func_01ffabc8(*(u8 **) (arg0 + 4) + 0xE0, 10, 1);
        *(void **) (F + 0x10C) = *(void **) (*(u8 **) (arg0 + 0x44) + 0x20);
        func_020117e8(*(void **) (arg0 + 4), 8, F + 0xFC, 0);
        p                   = (T78 *) (*(u8 **) (*(u8 **) (arg0 + 0x44) + 0x20) + 0x78);
        q                   = (T78 *) (*(u8 **) (data_0213e440 + 0xF8) + 0x78);
        z                   = p->c;
        *(s32 *) (F + 0x38) = z;
        dz                  = q->c - z;
        y                   = p->b;
        *(s32 *) (F + 0x3C) = y;
        dy                  = q->b - y;
        x                   = p->a;
        *(s32 *) (F + 0x40) = x;
        dx                  = q->a - x;
        *(s32 *) (F + 0x50) = dx;
        *(s32 *) (F + 0x54) = dy;
        *(s32 *) (F + 0x58) = dz;
        func_0201a49c(F + 0x5C);
        func_0201a49c(F + 0x88);
        *(s32 *) (F + 0x0) = -data_027e1118;
        func_01ffbf5c(F + 0x50, F + 0x0);
        p                      = (T78 *) (*(u8 **) (*(u8 **) (arg0 + 0x44) + 0x20) + 0x78);
        dz                     = *(s32 *) (F + 0x58);
        *(s32 *) (F + 0x44)    = dz;
        dy                     = *(s32 *) (F + 0x54);
        *(s32 *) (F + 0x48)    = dy;
        dx                     = *(s32 *) (F + 0x50);
        *(s32 *) (F + 0x4C)    = dx;
        x                      = p->a + dx;
        *(s32 *) (F + 0xF0)    = x;
        *(s32 *) (F + 0xF4)    = p->b + dy;
        *(s32 *) (F + 0xF8)    = p->c + dz;
        *(s32 *) (arg0 + 0x48) = x;
        w                      = *(s32 *) (F + 0xF4);
        *(s32 *) (F + 0x18)    = w;
        *(s32 *) (arg0 + 0x4C) = w;
        w                      = *(s32 *) (F + 0xF8);
        *(s32 *) (F + 0x1C)    = w;
        *(s32 *) (arg0 + 0x50) = w;
        *(u8 *) (F + 0xB2)     = 1;
        w                      = *(s32 *) (arg0 + 0x48);
        *(s32 *) (F + 0x20)    = w;
        *(s32 *) (F + 0x98)    = w;
        w                      = *(s32 *) (arg0 + 0x4C);
        *(s32 *) (F + 0x24)    = w;
        *(s32 *) (F + 0x9C)    = w;
        w                      = *(s32 *) (arg0 + 0x50);
        *(s32 *) (F + 0x28)    = w;
        *(s32 *) (F + 0xA0)    = w;
        func_020117e8(*(void **) (arg0 + 4), 6, F + 0x88, 0);
        *(u8 *) (F + 0x83)  = 0;
        *(s32 *) (F + 0x4)  = 0x1000;
        *(s32 *) (F + 0x10) = 0x1000;
        *(s32 *) (F + 0x78) = 0x1000;
        *(s32 *) (F + 0x8)  = 0x800;
        *(s32 *) (F + 0x14) = 0x800;
        *(s32 *) (F + 0x7C) = 0x800;
        w                   = *(s32 *) (arg0 + 0x48);
        *(s32 *) (F + 0x2C) = w;
        *(s32 *) (F + 0x6C) = w;
        w                   = *(s32 *) (arg0 + 0x4C);
        *(s32 *) (F + 0x30) = w;
        *(s32 *) (F + 0x70) = w;
        w                   = *(s32 *) (arg0 + 0x50);
        *(s32 *) (F + 0x34) = w;
        *(s32 *) (F + 0x74) = w;
        func_020117e8(*(void **) (arg0 + 4), 6, F + 0x5C, 0);
        *(u8 *) (arg0 + 0x54) = 1;
        func_02018acc(F + 0x88);
        func_02018acc(F + 0x5C);
        func_02018acc(F + 0xFC);
        return;
    }
    *(void **) (F + 0x10C) = *(void **) (*(u8 **) (arg0 + 0x44) + 0x20);
    func_020117e8(*(void **) (arg0 + 4), 8, F + 0xFC, 0);
    func_0201d0ac(F + 0xB4);
    *(u16 *) (F + 0xE4)   = 0xB2;
    *(void **) (F + 0xD0) = *(void **) (*(u8 **) (arg0 + 0x44) + 0x20);
    *(u8 *) (F + 0xE7)    = 0;
    *(s32 *) (F + 0xC4)   = 0x7F;
    func_020117e8(*(void **) (arg0 + 4), 3, F + 0xB4, 0);
    *(s32 *) (F + 0xC) = -0xA000;
    func_020b0590(*(void **) (arg0 + 0x44), *(Fx *) (F + 0xC), 1);
    func_02018acc(F + 0xB4);
    func_02018acc(F + 0xFC);
}
