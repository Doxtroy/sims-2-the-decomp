/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213df68[5];
extern Point data_0213df60[1];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021126c0(void) {
    Point *p;

    p    = &data_0213df68[0];
    p->x = 0x10000;
    p->y = 0x16000;
    p    = &data_0213df68[1];
    p->x = 0x10000;
    p->y = 0x3B000;
    p    = &data_0213df68[2];
    p->x = 0x10000;
    p->y = 0x60000;
    p    = &data_0213df68[3];
    p->x = 0x10000;
    p->y = 0x85000;
    p    = &data_0213df68[4];
    p->x = 0x10000;
    p->y = 0xAA000;
    p    = &data_0213df60[0];
    p->x = 0xE8000;
    p->y = 0x18000;
}
