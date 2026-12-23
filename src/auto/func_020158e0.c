#include "m2c.h"

typedef struct Func020158E0Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    s32 unk_14;
    s8 unk_18;
} Func020158E0Obj;

void func_020158e0(void *arg0, s32 arg1, s32 arg2) {
    Func020158E0Obj *obj = arg0;

    obj->unk_10 = arg1;
    obj->unk_14 = arg2;
    obj->unk_18 = 3;
}
