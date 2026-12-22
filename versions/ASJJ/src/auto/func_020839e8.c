#include "m2c.h"

extern void *data_0213df5c;

s32 func_020839e8(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2150) < (s32) M2C_FIELD(data_0213df5c, s32 *, 0x4814)) {
        return 1;
    }
    return 0;
}
