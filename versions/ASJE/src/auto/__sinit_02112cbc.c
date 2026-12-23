/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e3c0[2];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112cbc(void) {
    Point *p;

    p    = &data_0213e3c0[0];
    p->x = 0x3D000;
    p->y = 0x3D000;
    p    = &data_0213e3c0[1];
    p->x = 0x3D000;
    p->y = 0x90000;
}
