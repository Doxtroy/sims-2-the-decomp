#include "m2c.h"

typedef struct Func0209B9D8Obj {
    u8 unk_00[0x19];
    s8 unk_19;
    s8 unk_1A;
} Func0209B9D8Obj;

void func_0209b9d8(void *arg0, s8 arg1, s8 arg2) {
    Func0209B9D8Obj *obj = arg0;

    obj->unk_19 = arg1;
    obj->unk_1A = arg2;
}
