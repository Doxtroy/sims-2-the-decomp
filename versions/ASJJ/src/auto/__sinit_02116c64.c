/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e104[14];
extern Point data_0213e174[15];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02116c64(void) {
    Point *p;

    p    = &data_0213e104[0];
    p->x = 0x2000;
    p->y = 0x2000;
    p    = &data_0213e104[1];
    p->x = 0x2000;
    p->y = 0x1C000;
    p    = &data_0213e104[2];
    p->x = 0x2000;
    p->y = 0x36000;
    p    = &data_0213e104[3];
    p->x = 0x2000;
    p->y = 0x50000;
    p    = &data_0213e104[4];
    p->x = 0x2000;
    p->y = 0x6A000;
    p    = &data_0213e104[5];
    p->x = 0x2000;
    p->y = 0x84000;
    p    = &data_0213e104[6];
    p->x = 0xE5000;
    p->y = 0x36000;
    p    = &data_0213e104[7];
    p->x = 0xE5000;
    p->y = 0x50000;
    p    = &data_0213e104[8];
    p->x = 0xE5000;
    p->y = 0x6A000;
    p    = &data_0213e104[9];
    p->x = 0xE5000;
    p->y = 0x84000;
    p    = &data_0213e104[10];
    p->x = 0xE5000;
    p->y = 0x2000;
    p    = &data_0213e104[11];
    p->x = 0xE5000;
    p->y = 0x1C000;
    p    = &data_0213e104[12];
    p->x = 0x5000;
    p->y = 0xAA000;
    p    = &data_0213e104[13];
    p->x = 0xE5000;
    p->y = 0xAA000;
    p    = &data_0213e174[0];
    p->x = 0x2B000;
    p->y = 0x99000;
    p    = &data_0213e174[1];
    p->x = 0x44000;
    p->y = 0x99000;
    p    = &data_0213e174[2];
    p->x = 0x5D000;
    p->y = 0x99000;
    p    = &data_0213e174[3];
    p->x = 0x76000;
    p->y = 0x99000;
    p    = &data_0213e174[4];
    p->x = 0x8F000;
    p->y = 0x99000;
    p    = &data_0213e174[5];
    p->x = 0xA8000;
    p->y = 0x99000;
    p    = &data_0213e174[6];
    p->x = 0xC1000;
    p->y = 0x99000;
    p    = &data_0213e174[7];
    p->x = 0x1F000;
    p->y = 0xAF000;
    p    = &data_0213e174[8];
    p->x = 0x38000;
    p->y = 0xAF000;
    p    = &data_0213e174[9];
    p->x = 0x51000;
    p->y = 0xAF000;
    p    = &data_0213e174[10];
    p->x = 0x6A000;
    p->y = 0xAF000;
    p    = &data_0213e174[11];
    p->x = 0x83000;
    p->y = 0xAF000;
    p    = &data_0213e174[12];
    p->x = 0x9C000;
    p->y = 0xAF000;
    p    = &data_0213e174[13];
    p->x = 0xB5000;
    p->y = 0xAF000;
    p    = &data_0213e174[14];
    p->x = 0xCE000;
    p->y = 0xAF000;
}
