#include "m2c.h"

typedef struct Func020562E4Sub {
    u8 unk_00[4];
    s32 unk_04;
} Func020562E4Sub;

typedef struct Func020562E4Obj {
    u8 unk_00[8];
    Func020562E4Sub *unk_08;
} Func020562E4Obj;

void func_020562e4(void *arg0) {
    Func020562E4Obj *obj = arg0;

    obj->unk_08->unk_04 &= ~1;
}
