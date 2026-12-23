#include "m2c.h"

typedef struct Func020562F8Inner {
    u8 unk_00[0x4];
    s32 unk_04;
} Func020562F8Inner;

typedef struct Func020562F8Obj {
    u8 unk_00[0x8];
    Func020562F8Inner *unk_08;
} Func020562F8Obj;

void func_020562f8(void *arg0) {
    Func020562F8Obj *obj = arg0;

    obj->unk_08->unk_04 |= 1;
}
