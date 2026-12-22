/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W;
s32 func_020645f8(void *, W);

s32 func_02064574(u8 *arg0) {
    W w;
    u8 temp_r2;
    u8 temp_r2_2;

    temp_r2 = arg0[0x4659];
    if (temp_r2 == 2) {
        return 1;
    }
    if (temp_r2 != 0) {
        return 0;
    }
    temp_r2_2 = arg0[0x4658];
    if (temp_r2_2 == 2) {
        return 1;
    }
    if (temp_r2_2 != 0) {
        return 0;
    }
    w.v = *(s32 *) (arg0 + 0x4814);
    return func_020645f8(arg0, w);
}
