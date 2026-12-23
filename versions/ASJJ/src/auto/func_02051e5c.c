#include "globals.h"
#include "m2c.h"

extern M2C_UNK data_0213d8ac;
s32 func_02051e5c(s32 arg0, s32 arg1) {
    s32 a;
    s32 b;
    a = arg1 * 0x20;
    b = arg0 * 0x40;
    if (*(s32 *) (a + ((u8 *) &data_0213d8ac + b)) != 0) {
        return 1;
    }
    return 0;
}
