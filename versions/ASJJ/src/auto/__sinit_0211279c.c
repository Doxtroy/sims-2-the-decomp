/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213dff8[6];
extern Point data_0213dfb0[2];
extern Point data_0213dfd8[4];
extern Point data_0213dfc0[3];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211279c(void) {
    Point *p;

    p    = &data_0213dff8[0];
    p->x = 0x44000;
    p->y = 0x58000;
    p    = &data_0213dff8[1];
    p->x = 0x6B000;
    p->y = 0x58000;
    p    = &data_0213dff8[2];
    p->x = 0x92000;
    p->y = 0x58000;
    p    = &data_0213dff8[3];
    p->x = 0x44000;
    p->y = 0x7E000;
    p    = &data_0213dff8[4];
    p->x = 0x6B000;
    p->y = 0x7E000;
    p    = &data_0213dff8[5];
    p->x = 0x92000;
    p->y = 0x7E000;
    p    = &data_0213dfb0[0];
    p->x = 0xBE000;
    p->y = 0x6C000;
    p    = &data_0213dfb0[1];
    p->x = 0x44000;
    p->y = 0xA7000;
    p    = &data_0213dfd8[0];
    p->x = 0x6E000;
    p->y = 0xA6000;
    p    = &data_0213dfd8[1];
    p->x = 0x8B000;
    p->y = 0xA6000;
    p    = &data_0213dfd8[2];
    p->x = 0xA8000;
    p->y = 0xA6000;
    p    = &data_0213dfd8[3];
    p->x = 0xC5000;
    p->y = 0xA6000;
    p    = &data_0213dfc0[0];
    p->x = 0xE9000;
    p->y = 0x59000;
    p    = &data_0213dfc0[1];
    p->x = 0xE9000;
    p->y = 0x7F000;
    p    = &data_0213dfc0[2];
    p->x = 0xE9000;
    p->y = 0xA5000;
}
