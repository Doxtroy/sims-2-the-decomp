/* compiler: 1.2/sp2p3 -pragma "opt_dead_assignments off" */
#include "m2c.h"

typedef struct {
    s32 x;
    s32 y;
} V2;

void func_020bfb1c(u8 *a);
u8 func_020c0404(u8 *a, s32 x, s32 y, s32 w, s32 h);
void func_020c1eb4(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_020d59bc(s32 a);
void func_0203f1b8(void *a, s32 b, s32 c);
void func_020c030c(u8 *a);

extern u16 data_02127748[];

void func_020bf8f0(u8 *arg0) {
    s32 x;
    s32 y;
    u8 *t;
    u8 *m;
    V2 *pp;
    u8 *r;
    s32 j;
    u8 *q;
    s32 i;
    volatile V2 p; // volatile: dead copy of the position kept on the stack
    u8 sel;
    u8 *map;
    s32 idx;

    if (*(s32 *) (*(u8 **) (arg0 + 0x130) + 0x30) == 1) {
        func_020bfb1c(arg0);
        return;
    }
    m = *(u8 **) (arg0 + 0x128);
    t = *(u8 **) (m + 0x140);
    if (*(u8 *) (m + 0x58) != 0) {
        pp = (V2 *) (m + 0x50);
    } else {
        pp = (V2 *) (m + 0x48);
    }
    p.x                     = pp->x;
    p.y                     = pp->y;
    x                       = ((*(s32 *) (arg0 + 0x80) >> 12) + (*(s32 *) (arg0 + 0x144) >> 12) - 40 + (pp->x >> 12)) >> 2;
    y                       = ((*(s32 *) (arg0 + 0x84) >> 12) + (*(s32 *) (arg0 + 0x148) >> 12) - 24 + (pp->y >> 12)) >> 2;
    *(u8 *) (arg0 + 0x16c)  = func_020c0404(arg0, x, y, *(s32 *) (arg0 + 0x108), *(s32 *) (arg0 + 0x10c));
    *(s32 *) (arg0 + 0x14c) = x;
    *(s32 *) (arg0 + 0x150) = y;
    if (*(u8 *) (arg0 + 0x16c) != 0) {
        func_020c1eb4(*(s32 *) (arg0 + 0x12c), x, y, *(u8 *) (arg0 + 0x168), *(s32 *) (*(u8 **) (arg0 + 0x128) + 0x140));
        *(u32 *) (*(u8 **) (arg0 + 0x12c) + 4) |= 1;
        if (*(s32 *) (arg0 + 0x154) != x || *(s32 *) (arg0 + 0x158) != y) {
            func_020d59bc(0x14e);
        }
        *(s32 *) (arg0 + 0x154) = x;
        *(s32 *) (arg0 + 0x158) = y;
        *(u32 *) (arg0 + 0xa4)  = (*(u32 *) (arg0 + 0xa4) & ~0xf000) | 0xb000;
        q                       = *(u8 **) (arg0 + 0x128);
        i                       = *(u8 *) (t + 0x14);
        map                     = t + 0x1c;
        idx                     = y * *(u16 *) (t + 0xc) + x;
        map += i * 4;
        sel = *(u8 *) (idx + (s32) map);
        for (i = 0; i < *(u8 *) (*(u8 **) (q + 0x140) + 0x14); i++) {
            *(u16 *) (q + (i + 3) * 2 + 0x28) = data_02127748[(i == sel) + 3];
        }
        func_0203f1b8(q + 0x28, 0xf0, 0x10);
    } else {
        *(u32 *) (arg0 + 0xa4) = (*(u32 *) (arg0 + 0xa4) & ~0xf000) | 0xc000;
        r                      = *(u8 **) (arg0 + 0x128);
        for (j = 0; j < *(u8 *) (*(u8 **) (r + 0x140) + 0x14); j++) {
            *(u16 *) (r + (j + 3) * 2 + 0x28) = data_02127748[3];
        }
        func_0203f1b8(r + 0x28, 0xf0, 0x10);
    }
    func_020c030c(arg0);
}
