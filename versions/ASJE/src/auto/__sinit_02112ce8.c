/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e3e0[4];
extern Point data_0213e3d0[2];
extern s32 data_021323f0[];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112ce8(void) {
    Point *p;

    p                = &data_0213e3e0[0];
    p->x             = 0x37000;
    p->y             = 0x29000;
    p                = &data_0213e3e0[1];
    p->x             = 0x37000;
    p->y             = 0x4D000;
    p                = &data_0213e3e0[2];
    p->x             = 0x37000;
    p->y             = 0x71000;
    p                = &data_0213e3e0[3];
    p->x             = 0x37000;
    p->y             = 0x95000;
    p                = &data_0213e3d0[0];
    p->x             = 0x37000;
    p->y             = 0xD000;
    p                = &data_0213e3d0[1];
    p->x             = 0x37000;
    p->y             = 0xB2000;
    data_021323f0[1] = 0;
    data_021323f0[3] = 0x1000;
}
