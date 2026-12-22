#include "m2c.h"

typedef struct Func020480D0Rec {
    s32 unk_00;
    u8 unk_04[0x1C];
} Func020480D0Rec;

typedef struct Func020480D0Obj {
    u8 unk_00[0xDB0];
    Func020480D0Rec unk_DB0[2];
} Func020480D0Obj;

s32 func_020480d0(s32 arg0, s32 arg1) {
    Func020480D0Obj *obj = (Func020480D0Obj *) arg0;

    return obj->unk_DB0[arg1].unk_00;
}
