#include "m2c.h"

extern void *data_0213df5c;
extern s32 data_02141ff0;

s32 func_020cbac0(void) {
    if (M2C_FIELD(data_0213df5c, s32 *, 0x47a4) != 0) {
        return data_02141ff0;
    }
    return 0;
}
