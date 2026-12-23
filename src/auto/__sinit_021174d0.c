/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0214012c[6];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021174d0(void) {
    Point *p;

    p    = &data_0214012c[0];
    p->x = 0x1B000;
    p->y = 0xAB000;
    p    = &data_0214012c[1];
    p->x = 0x43000;
    p->y = 0xAB000;
    p    = &data_0214012c[2];
    p->x = 0x6B000;
    p->y = 0xAB000;
    p    = &data_0214012c[3];
    p->x = 0x93000;
    p->y = 0xAB000;
    p    = &data_0214012c[4];
    p->x = 0xBB000;
    p->y = 0xAB000;
    p    = &data_0214012c[5];
    p->x = 0xE3000;
    p->y = 0xAB000;
}
