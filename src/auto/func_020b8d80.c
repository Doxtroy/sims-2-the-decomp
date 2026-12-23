#include "m2c.h"

typedef struct Func020B8D80Obj {
    s32 unk_00;
    s32 unk_04;
    s8 unk_08;
    s8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
    s8 unk_0C;
} Func020B8D80Obj;

void func_020b8d80(void *arg0, s32 arg1) {
    Func020B8D80Obj *obj = (Func020B8D80Obj *) arg0;

    obj->unk_00 = arg1;
    obj->unk_04 = 0;
    obj->unk_08 = 0;
    obj->unk_09 = 0;
    obj->unk_0C = 0;
    obj->unk_0A = 0xFF;
    obj->unk_0B = 0xFF;
}
