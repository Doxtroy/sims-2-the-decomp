/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e048[4];
extern Point data_0213e038[2];
extern s32 data_02132020[];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112910(void) {
    Point *p;

    p                = &data_0213e048[0];
    p->x             = 0x37000;
    p->y             = 0x29000;
    p                = &data_0213e048[1];
    p->x             = 0x37000;
    p->y             = 0x4D000;
    p                = &data_0213e048[2];
    p->x             = 0x37000;
    p->y             = 0x71000;
    p                = &data_0213e048[3];
    p->x             = 0x37000;
    p->y             = 0x95000;
    p                = &data_0213e038[0];
    p->x             = 0x37000;
    p->y             = 0xD000;
    p                = &data_0213e038[1];
    p->x             = 0x37000;
    p->y             = 0xB2000;
    data_02132020[1] = 0;
    data_02132020[3] = 0x1000;
}
