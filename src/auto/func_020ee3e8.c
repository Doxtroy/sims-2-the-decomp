#include "m2c.h"

typedef struct Func020EE3E8Obj {
    u8 unk_00[0x2C];
    s32 unk_2C;
} Func020EE3E8Obj;

void func_020ee3e8(void *arg0, s32 arg1) {
    Func020EE3E8Obj *obj = arg0;
    obj->unk_2C          = arg1;
}
