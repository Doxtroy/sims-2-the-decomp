/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e4d0[6];
extern Point data_0213e488[2];
extern Point data_0213e4b0[4];
extern Point data_0213e498[3];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112cb0(void) {
    Point *p;

    p    = &data_0213e4d0[0];
    p->x = 0x44000;
    p->y = 0x58000;
    p    = &data_0213e4d0[1];
    p->x = 0x6B000;
    p->y = 0x58000;
    p    = &data_0213e4d0[2];
    p->x = 0x92000;
    p->y = 0x58000;
    p    = &data_0213e4d0[3];
    p->x = 0x44000;
    p->y = 0x7E000;
    p    = &data_0213e4d0[4];
    p->x = 0x6B000;
    p->y = 0x7E000;
    p    = &data_0213e4d0[5];
    p->x = 0x92000;
    p->y = 0x7E000;
    p    = &data_0213e488[0];
    p->x = 0xBE000;
    p->y = 0x6C000;
    p    = &data_0213e488[1];
    p->x = 0x44000;
    p->y = 0xA7000;
    p    = &data_0213e4b0[0];
    p->x = 0x6E000;
    p->y = 0xA6000;
    p    = &data_0213e4b0[1];
    p->x = 0x8B000;
    p->y = 0xA6000;
    p    = &data_0213e4b0[2];
    p->x = 0xA8000;
    p->y = 0xA6000;
    p    = &data_0213e4b0[3];
    p->x = 0xC5000;
    p->y = 0xA6000;
    p    = &data_0213e498[0];
    p->x = 0xE9000;
    p->y = 0x59000;
    p    = &data_0213e498[1];
    p->x = 0xE9000;
    p->y = 0x7F000;
    p    = &data_0213e498[2];
    p->x = 0xE9000;
    p->y = 0xA5000;
}
