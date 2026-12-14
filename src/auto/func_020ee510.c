#include "m2c.h"

typedef struct Func020EE510Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    u8 unk_0C[0xC];
    s32 unk_18;
} Func020EE510Obj;

void func_020ee510(Func020EE510Obj *arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        arg0->unk_08 = arg1;
    }
    if (arg2 != 0) {
        arg0->unk_18 = arg2;
    }
}
