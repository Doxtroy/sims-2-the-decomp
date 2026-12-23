/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_02138d34[5];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021122b4(void) {
    Point *p;

    p    = &data_02138d34[0];
    p->x = 0x19000;
    p->y = 0x38000;
    p    = &data_02138d34[1];
    p->x = 0x19000;
    p->y = 0x48000;
    p    = &data_02138d34[2];
    p->x = 0x19000;
    p->y = 0x59000;
    p    = &data_02138d34[3];
    p->x = 0x19000;
    p->y = 0x69000;
    p    = &data_02138d34[4];
    p->x = 0x19000;
    p->y = 0x78000;
}
