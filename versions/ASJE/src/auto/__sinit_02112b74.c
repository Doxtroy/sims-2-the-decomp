/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e390[6];
extern Point data_0213e348[2];
extern Point data_0213e370[4];
extern Point data_0213e358[3];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112b74(void) {
    Point *p;

    p    = &data_0213e390[0];
    p->x = 0x44000;
    p->y = 0x58000;
    p    = &data_0213e390[1];
    p->x = 0x6B000;
    p->y = 0x58000;
    p    = &data_0213e390[2];
    p->x = 0x92000;
    p->y = 0x58000;
    p    = &data_0213e390[3];
    p->x = 0x44000;
    p->y = 0x7E000;
    p    = &data_0213e390[4];
    p->x = 0x6B000;
    p->y = 0x7E000;
    p    = &data_0213e390[5];
    p->x = 0x92000;
    p->y = 0x7E000;
    p    = &data_0213e348[0];
    p->x = 0xBE000;
    p->y = 0x6C000;
    p    = &data_0213e348[1];
    p->x = 0x44000;
    p->y = 0xA7000;
    p    = &data_0213e370[0];
    p->x = 0x6E000;
    p->y = 0xA6000;
    p    = &data_0213e370[1];
    p->x = 0x8B000;
    p->y = 0xA6000;
    p    = &data_0213e370[2];
    p->x = 0xA8000;
    p->y = 0xA6000;
    p    = &data_0213e370[3];
    p->x = 0xC5000;
    p->y = 0xA6000;
    p    = &data_0213e358[0];
    p->x = 0xE9000;
    p->y = 0x59000;
    p    = &data_0213e358[1];
    p->x = 0xE9000;
    p->y = 0x7F000;
    p    = &data_0213e358[2];
    p->x = 0xE9000;
    p->y = 0xA5000;
}
