/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

struct Grid {
    u8 cell[32][48];
    s32 f600;
    u8 f604;
    u8 f605;
};

struct Ent {
    u8 pad[0x300];
    u8 f300;
    u8 f301;
};

extern "C" {
extern u8 data_021307c4[];
extern Ent data_0213e238[];
void func_0201872c(...);
void func_02018ac8(u8 *arg0);
void func_02018a98(u8 *arg0, s32 arg1);
u8 *func_02046894(s32, s32, s32);
Grid *func_020468a0(s32, s32, s32);
void func_020b369c(Grid *, Ent *);
u8 *func_02044580(s32);
void func_020bb824(void *, s32, u8 *, s32, s32, s32);
void func_02029d64(u8 *);
void func_020bb91c(void *, s32, u8 *, s32, u8);

u8 *func_0202a7d4(u8 *arg0, u8 *arg1) {
    u8 *p;
    Grid *g;
    Ent *e;
    u32 i;
    u32 j;
    u8 *q;
    u8 *pal;

    func_0201872c(arg0, arg1, arg0 + 0x18);
    *(u32 *) arg0 = (u32) data_021307c4;
    p             = arg0 + 0x18;
    func_02018ac8(p);
    func_02018a98(p, 0xF);
    *(u32 *) (p + 0x10)    = 0;
    *(u32 *) (arg0 + 0x3C) = 0;
    *(u32 *) (arg0 + 0x40) = 0;
    *(u32 *) (arg0 + 0x44) = 0;
    *(u32 *) (arg0 + 0x4C) = 0;
    *(u16 *) (arg0 + 0x10) = 0xF;
    ((VA *) arg0)->f3(*(s32 *) (arg1 + 4));
    *(u8 **) (arg0 + 0x34) = func_02046894(0x400, 3, 4);
    g                      = func_020468a0(0x608, 3, 4);
    if (g != 0) {
        g->f605 = 0;
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 48; j++) {
                g->cell[i][j] = 1;
            }
        }
        g->f600 = 4;
    }
    *(Grid **) (arg0 + 0x30) = g;
    *(u8 *) (arg0 + 0x2C)    = 0;
    *(u8 *) (arg0 + 0x2D)    = 0;
    e                        = &data_0213e238[*(s32 *) (arg0 + 0x28)];
    if (e->f300 & 1) {
        *(s32 *) (arg0 + 0x48) = e->f301;
        *(u8 *) (arg0 + 0x2D)  = 1;
        func_020b369c(*(Grid **) (arg0 + 0x30), e);
        (*(Grid **) (arg0 + 0x30))->f605 = e->f301;
        pal                              = func_02044580(0x178C) + (*(Grid **) (arg0 + 0x30))->f605 * 32;
        func_020bb824(*(u8 **) (arg0 + 4) + 0x1A4, 0, pal, 0x20, 0, 0);
        func_02029d64(arg0);
    } else {
        *(s32 *) (arg0 + 0x48) = 0;
        pal                    = func_02044580(0x178C) + (*(Grid **) (arg0 + 0x30))->f605 * 32;
        func_020bb824(*(u8 **) (arg0 + 4) + 0x1A4, 0, pal, 0x20, 0, 0);
        for (q = *(u8 **) (arg0 + 0x34); q < *(u8 **) (arg0 + 0x34) + 0x400; q++) {
            *q = 0x11;
        }
        func_020bb91c(*(u8 **) (arg0 + 4) + 0x1A4, 0, *(u8 **) (arg0 + 0x34), 0x400, 0);
    }
    return arg0;
}
}
