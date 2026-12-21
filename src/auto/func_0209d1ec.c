/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[0x300];
} Blk;
typedef struct {
    u8 p0[0x2c];
    s32 f2c;
    u8 p1[4];
    s32 f34;
    u8 p2[0x10];
    Blk b48;
    s32 f648;
    u8 f64c, f64d, f64e;
    u8 p3;
    Blk b650;
    s32 fc50;
    u8 fc54, fc55, fc56;
    u8 p4;
    s32 fc58, fc5c, fc60, fc64;
    u8 fc68;
} A;
typedef struct {
    Blk b;
    s32 f600;
    u8 f604, f605, f606;
} G;
typedef struct {
    G *p;
} GG;

extern GG data_0213e5a0;
void func_0209cf74(void *, s32, s32);
void func_020b3cbc(void *, s32, s32, s32, s32);
void func_020b3b8c(void *, s32, s32, s32, s32, s32);

void func_0209d1ec(A *arg0) {
    G *g;
    s32 row;
    s32 col;
    s32 flag;

    switch (arg0->f34) {
        case 0:
        case 1:
            func_0209cf74(arg0, arg0->f34 == 1 ? 1 : 0, 0);
            break;
        case 2:
            g          = data_0213e5a0.p;
            arg0->b650 = g->b;
            arg0->fc50 = g->f600;
            arg0->fc54 = g->f604;
            arg0->fc55 = g->f605;
            arg0->fc56 = g->f606;
            if (arg0->fc68 == 0) {
                return;
            }
            row = (arg0->fc5c - 8) >> 2;
            col = (arg0->fc58 - 0x20) >> 2;
            if (row == arg0->fc60 && col == arg0->fc64) {
                *(u8 *) ((u8 *) (row * 0x30 + (s32) arg0) + col + 0x650) = data_0213e5a0.p->f600;
            } else {
                func_020b3cbc(&arg0->b650, arg0->fc64, arg0->fc60, col, row);
            }
            break;
        case 4:
        case 5:
            flag       = arg0->f34 == 5 ? 1 : 0;
            g          = data_0213e5a0.p;
            arg0->b650 = g->b;
            arg0->fc50 = g->f600;
            arg0->fc54 = g->f604;
            arg0->fc55 = g->f605;
            arg0->fc56 = g->f606;
            if (arg0->fc68 == 0) {
                return;
            }
            row = (arg0->fc5c - 8) >> 2;
            col = (arg0->fc58 - 0x20) >> 2;
            if (row == arg0->fc60 && col == arg0->fc64) {
                *(u8 *) ((u8 *) (row * 0x30 + (s32) arg0) + col + 0x650) = data_0213e5a0.p->f600;
            } else {
                func_020b3b8c(&arg0->b650, arg0->fc64, arg0->fc60, col, row, flag);
            }
            break;
    }
}
