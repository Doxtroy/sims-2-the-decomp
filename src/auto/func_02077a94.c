#include "m2c.h"

typedef struct Func02077A94Obj {
    s8 unk_00;
    u8 unk_01[0x22];
    s8 unk_23;
    u8 unk_24[4];
    s32 unk_28;
} Func02077A94Obj;

void func_02077a94(void *arg0) {
    Func02077A94Obj *obj = arg0;

    obj->unk_28 = 0x80000000;
    obj->unk_00 = 0;
    obj->unk_23 = 0;
}
