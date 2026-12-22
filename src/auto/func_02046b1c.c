#include "m2c.h"

typedef struct Func02046B1CObj {
    u8 unk_00[0x8];
    s32 unk_08;
} Func02046B1CObj;

void func_02046b1c(void *arg0, s32 arg1) {
    Func02046B1CObj *obj = arg0;

    obj->unk_08 = arg1;
}
