#include "m2c.h"

typedef struct Func0209b7bcObj {
    u8 unk_00[0x1C];
    s8 unk_1C;
    s8 unk_1D;
    s8 unk_1E;
} Func0209b7bcObj;

void func_0209b7bc(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    Func0209b7bcObj *obj = arg0;

    obj->unk_1C = arg1;
    obj->unk_1D = arg2;
    obj->unk_1E = arg3;
}
