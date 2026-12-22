/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_027e1124;
s64 func_0210f7cc(s64 num, s64 den);

void func_02052b90(s32 *arg0, u32 arg1) {
    volatile s32 buf[10]; // volatile: target keeps every dead frame store (sp+4..sp+0x24)
    s32 t;

    buf[0] = data_027e1124;
    switch (arg1) {
        case 1:
            buf[1] = 0x2D000;
            buf[5] = 0x2D000;
            buf[0] = 0x2D000;
            break;
        case 2:
            buf[2] = 0x5A000;
            buf[6] = 0x5A000;
            buf[0] = 0x5A000;
            break;
        case 3:
            buf[3] = 0xB4000;
            buf[7] = 0xB4000;
            buf[0] = 0xB4000;
            break;
        case 4:
            buf[4] = 0x10E000;
            buf[8] = 0x10E000;
            buf[0] = 0x10E000;
            break;
    }
    t      = buf[0];
    buf[9] = t;
    *arg0  = func_0210f7cc((s64) t * 0x3243, 0xB4000);
}
