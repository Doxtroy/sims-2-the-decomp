#include "m2c.h"

typedef struct Func01FFAB70Obj {
    u8 unk_00[0x4C];
    s32 unk_4C;
} Func01FFAB70Obj;

void func_01ffab70(void *arg0, s32 arg1) {
    Func01FFAB70Obj *obj = arg0;
    obj->unk_4C          = arg1;
}
