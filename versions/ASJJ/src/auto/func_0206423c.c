#include "m2c.h"

void func_0206423c(u8 *arg0) {
    arg0 = arg0 + 0x4000;
    if (*(s32 *) (arg0 + 0x818) == (s32) 0x80000000) {
        *(s32 *) (arg0 + 0x818) = *(s32 *) (arg0 + 0x814);
    }
}
