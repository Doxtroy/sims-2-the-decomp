#include "m2c.h"

typedef struct Func020DAC18Obj {
    u8 unk_00[0x14];
    u8 unk_14;
} Func020DAC18Obj;

u8 func_020dac18(void *arg0) {
    Func020DAC18Obj *obj = arg0;

    return obj->unk_14;
}
