/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_0203c744(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5) {
    s32 x;
    s32 y;
    u16 *p;

    for (y = 0; y < arg4; y++) {
        p = (u16 *) (arg0 + ((arg2 + y) << 6) + arg1 * 2);
        for (x = 0; x < arg3; x++) {
            *p++ = arg5;
        }
    }
}
