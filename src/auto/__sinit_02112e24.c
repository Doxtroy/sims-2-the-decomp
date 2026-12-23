/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e520[4];
extern Point data_0213e510[2];
extern s32 data_02132530[];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112e24(void) {
    Point *p;

    p                = &data_0213e520[0];
    p->x             = 0x37000;
    p->y             = 0x29000;
    p                = &data_0213e520[1];
    p->x             = 0x37000;
    p->y             = 0x4D000;
    p                = &data_0213e520[2];
    p->x             = 0x37000;
    p->y             = 0x71000;
    p                = &data_0213e520[3];
    p->x             = 0x37000;
    p->y             = 0x95000;
    p                = &data_0213e510[0];
    p->x             = 0x37000;
    p->y             = 0xD000;
    p                = &data_0213e510[1];
    p->x             = 0x37000;
    p->y             = 0xB2000;
    data_02132530[1] = 0;
    data_02132530[3] = 0x1000;
}
