#include "m2c.h"

typedef struct Func02048108Rec {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0x10];
} Func02048108Rec;

typedef struct Func02048108Obj {
    u8 unk_00[0xDF0];
    Func02048108Rec unk_DF0[1];
} Func02048108Obj;

void func_02048108(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Func02048108Obj *obj = (Func02048108Obj *) arg0;

    obj->unk_DF0[arg2].unk_00 = arg1;
    obj->unk_DF0[arg2].unk_04 = arg3;
    obj->unk_DF0[arg2].unk_08 = arg4;
    obj->unk_DF0[arg2].unk_0C = arg5;
}
