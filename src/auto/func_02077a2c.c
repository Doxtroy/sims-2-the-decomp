#include "m2c.h"

typedef struct Func02077A2CObj {
    s8 unk_00;
    u8 unk_01[0x22];
} Func02077A2CObj;

s32 func_02077a2c(s32 arg0, s32 arg1) {
    Func02077A2CObj *obj = (Func02077A2CObj *) arg0;

    if ((obj->unk_01[arg1] & 2) == 2) {
        return 1;
    }
    return 0;
}
