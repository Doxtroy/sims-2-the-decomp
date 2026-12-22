#include "m2c.h"

extern void *data_0213df5c;

void func_020405d8(s32 arg0, u8 *arg1) {
    s8 var_r1;

    if (*arg1 != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    M2C_FIELD(data_0213df5c, s8 *, 0x21e0) = var_r1;
}
