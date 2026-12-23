#include "m2c.h"

typedef struct Func020A8688Obj {
    u8 unk_000[0xA6C];
    u8 unk_A6C;
} Func020A8688Obj;

void func_020a8688(s32 arg0, void *arg1) {
    Func020A8688Obj *obj = arg1;

    obj->unk_A6C |= 2;
}
