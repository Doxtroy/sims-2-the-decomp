#include "m2c.h"

typedef struct Func02095C94Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
} Func02095C94Obj;

void func_02095cac(Func02095C94Obj *, s32);

void func_02095c94(void *arg0, s32 arg1) {
    Func02095C94Obj *obj = arg0;

    obj->unk_08 = 0;
    obj->unk_0C = 0;
    func_02095cac(obj, arg1);
}
