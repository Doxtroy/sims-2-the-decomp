#include "m2c.h"

typedef struct Func020682C4Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020682C4Obj;

void func_020682c4(void *arg0, s32 arg1) {
    Func020682C4Obj *obj = arg0;

    obj->unk_04 |= arg1;
}
