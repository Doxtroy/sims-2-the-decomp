#include "m2c.h"

typedef struct Func020ec5b8Obj {
    s32 unk_00;
    s32 unk_04;
    s16 unk_08;
    s16 unk_0A;
} Func020ec5b8Obj;

void func_020ec5b8(void *arg0, s16 arg1) {
    Func020ec5b8Obj *obj = arg0;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_08 = 0;
    obj->unk_0A = arg1;
}
