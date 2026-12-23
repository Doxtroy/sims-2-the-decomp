/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213fc54[6];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02116fbc(void) {
    Point *p;

    p    = &data_0213fc54[0];
    p->x = 0x1B000;
    p->y = 0xAB000;
    p    = &data_0213fc54[1];
    p->x = 0x43000;
    p->y = 0xAB000;
    p    = &data_0213fc54[2];
    p->x = 0x6B000;
    p->y = 0xAB000;
    p    = &data_0213fc54[3];
    p->x = 0x93000;
    p->y = 0xAB000;
    p    = &data_0213fc54[4];
    p->x = 0xBB000;
    p->y = 0xAB000;
    p    = &data_0213fc54[5];
    p->x = 0xE3000;
    p->y = 0xAB000;
}
