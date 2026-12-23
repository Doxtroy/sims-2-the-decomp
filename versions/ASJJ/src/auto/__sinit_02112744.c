/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213df90[4];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112744(void) {
    Point *p;

    p    = &data_0213df90[0];
    p->x = 0xFB000;
    p->y = 0x2E000;
    p    = &data_0213df90[1];
    p->x = 0xFB000;
    p->y = 0x50000;
    p    = &data_0213df90[2];
    p->x = 0xFB000;
    p->y = 0x72000;
    p    = &data_0213df90[3];
    p->x = 0xFB000;
    p->y = 0x94000;
}
