/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern void *data_0213df5c;

void func_02073324(void *arg0) {
    s32 temp_r3;

    temp_r3 = M2C_FIELD(data_0213df5c, s32 *, 0x4814);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2D4) <= temp_r3) {
        M2C_FIELD(arg0, s32 *, 0x2D4) = (s32) (temp_r3 + 0x93A80);
    }
}
