/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_ov008_0214b210[3];
extern Point data_ov008_0214b228[3];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov008_0214b010(void) {
    Point *p;

    p    = &data_ov008_0214b210[0];
    p->x = 0x10000;
    p->y = 0x42000;
    p    = &data_ov008_0214b210[1];
    p->x = 0x10000;
    p->y = 0x70000;
    p    = &data_ov008_0214b210[2];
    p->x = 0x10000;
    p->y = 0x9E000;
    p    = &data_ov008_0214b228[0];
    p->x = 0xE7000;
    p->y = 0x42000;
    p    = &data_ov008_0214b228[1];
    p->x = 0xE7000;
    p->y = 0x70000;
    p    = &data_ov008_0214b228[2];
    p->x = 0xE7000;
    p->y = 0x9E000;
}
