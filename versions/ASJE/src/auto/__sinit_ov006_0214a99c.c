/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_ov006_0214aae0[6];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov006_0214a99c(void) {
    Point *p;

    p    = &data_ov006_0214aae0[0];
    p->x = 0x24000;
    p->y = 0x31000;
    p    = &data_ov006_0214aae0[1];
    p->x = 0x4B000;
    p->y = 0x31000;
    p    = &data_ov006_0214aae0[2];
    p->x = 0x24000;
    p->y = 0x56000;
    p    = &data_ov006_0214aae0[3];
    p->x = 0x4B000;
    p->y = 0x56000;
    p    = &data_ov006_0214aae0[4];
    p->x = 0x24000;
    p->y = 0x7B000;
    p    = &data_ov006_0214aae0[5];
    p->x = 0x4B000;
    p->y = 0x7B000;
}
