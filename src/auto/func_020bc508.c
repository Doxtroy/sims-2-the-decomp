#include "m2c.h"

typedef struct Func020BC508Obj {
    s32 unk_00;
    u16 unk_04;
    u16 unk_06;
    u8 unk_08;
} Func020BC508Obj;

void func_020bc508(void *arg0) {
    Func020BC508Obj *obj = arg0;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_06 = 0xFFFF;
    obj->unk_08 = 0;
}
