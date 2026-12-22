#include "m2c.h"

typedef struct Func020C409CObj {
    s16 unk_00;
    u8 unk_02[0x2];
    s32 unk_04;
} Func020C409CObj;

void func_020c409c(void *arg0, s32 arg1, s16 arg2) {
    Func020C409CObj *obj = arg0;

    obj->unk_04 = arg1;
    obj->unk_00 = arg2;
}
