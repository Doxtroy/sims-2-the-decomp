/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e068[3];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021129a8(void) {
    Point *p;

    p    = &data_0213e068[0];
    p->x = 0x39000;
    p->y = 0x2A000;
    p    = &data_0213e068[1];
    p->x = 0xE9000;
    p->y = 0x44000;
    p    = &data_0213e068[2];
    p->x = 0xB8000;
    p->y = 0x9000;
}
