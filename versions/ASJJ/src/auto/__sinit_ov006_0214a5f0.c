/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_ov006_0214a720[6];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov006_0214a5f0(void) {
    Point *p;

    p    = &data_ov006_0214a720[0];
    p->x = 0x24000;
    p->y = 0x31000;
    p    = &data_ov006_0214a720[1];
    p->x = 0x4B000;
    p->y = 0x31000;
    p    = &data_ov006_0214a720[2];
    p->x = 0x24000;
    p->y = 0x56000;
    p    = &data_ov006_0214a720[3];
    p->x = 0x4B000;
    p->y = 0x56000;
    p    = &data_ov006_0214a720[4];
    p->x = 0x24000;
    p->y = 0x7B000;
    p    = &data_ov006_0214a720[5];
    p->x = 0x4B000;
    p->y = 0x7B000;
}
