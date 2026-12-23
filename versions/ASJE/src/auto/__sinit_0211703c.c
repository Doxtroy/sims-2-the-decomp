/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e49c[14];
extern Point data_0213e50c[15];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211703c(void) {
    Point *p;

    p    = &data_0213e49c[0];
    p->x = 0x2000;
    p->y = 0x2000;
    p    = &data_0213e49c[1];
    p->x = 0x2000;
    p->y = 0x1C000;
    p    = &data_0213e49c[2];
    p->x = 0x2000;
    p->y = 0x36000;
    p    = &data_0213e49c[3];
    p->x = 0x2000;
    p->y = 0x50000;
    p    = &data_0213e49c[4];
    p->x = 0x2000;
    p->y = 0x6A000;
    p    = &data_0213e49c[5];
    p->x = 0x2000;
    p->y = 0x84000;
    p    = &data_0213e49c[6];
    p->x = 0xE5000;
    p->y = 0x36000;
    p    = &data_0213e49c[7];
    p->x = 0xE5000;
    p->y = 0x50000;
    p    = &data_0213e49c[8];
    p->x = 0xE5000;
    p->y = 0x6A000;
    p    = &data_0213e49c[9];
    p->x = 0xE5000;
    p->y = 0x84000;
    p    = &data_0213e49c[10];
    p->x = 0xE5000;
    p->y = 0x2000;
    p    = &data_0213e49c[11];
    p->x = 0xE5000;
    p->y = 0x1C000;
    p    = &data_0213e49c[12];
    p->x = 0x5000;
    p->y = 0xAA000;
    p    = &data_0213e49c[13];
    p->x = 0xE5000;
    p->y = 0xAA000;
    p    = &data_0213e50c[0];
    p->x = 0x2B000;
    p->y = 0x99000;
    p    = &data_0213e50c[1];
    p->x = 0x44000;
    p->y = 0x99000;
    p    = &data_0213e50c[2];
    p->x = 0x5D000;
    p->y = 0x99000;
    p    = &data_0213e50c[3];
    p->x = 0x76000;
    p->y = 0x99000;
    p    = &data_0213e50c[4];
    p->x = 0x8F000;
    p->y = 0x99000;
    p    = &data_0213e50c[5];
    p->x = 0xA8000;
    p->y = 0x99000;
    p    = &data_0213e50c[6];
    p->x = 0xC1000;
    p->y = 0x99000;
    p    = &data_0213e50c[7];
    p->x = 0x1F000;
    p->y = 0xAF000;
    p    = &data_0213e50c[8];
    p->x = 0x38000;
    p->y = 0xAF000;
    p    = &data_0213e50c[9];
    p->x = 0x51000;
    p->y = 0xAF000;
    p    = &data_0213e50c[10];
    p->x = 0x6A000;
    p->y = 0xAF000;
    p    = &data_0213e50c[11];
    p->x = 0x83000;
    p->y = 0xAF000;
    p    = &data_0213e50c[12];
    p->x = 0x9C000;
    p->y = 0xAF000;
    p    = &data_0213e50c[13];
    p->x = 0xB5000;
    p->y = 0xAF000;
    p    = &data_0213e50c[14];
    p->x = 0xCE000;
    p->y = 0xAF000;
}
