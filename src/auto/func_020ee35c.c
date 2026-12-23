#include "m2c.h"

typedef struct Func020ee35cObj {
    u8 unk_00[0x2C];
    s32 unk_2C;
    u8 unk_30[0x2];
    u16 unk_32;
} Func020ee35cObj;

s32 func_020ee35c(void *arg0) {
    Func020ee35cObj *obj = arg0;
    s32 temp_r2;

    obj->unk_32 = (u16) (obj->unk_32 & ~1);
    temp_r2     = obj->unk_2C;
    obj->unk_2C = 0;
    return temp_r2;
}
