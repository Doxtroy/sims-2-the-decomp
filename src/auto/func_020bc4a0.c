#include "m2c.h"

typedef struct Func020BC4A0Obj {
    u8 unk_00[0x4];
    s16 unk_04;
} Func020BC4A0Obj;

void func_020bc4a0(void *arg0, s16 arg1) {
    Func020BC4A0Obj *obj = arg0;

    obj->unk_04 = arg1;
}
