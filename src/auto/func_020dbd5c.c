/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dbd5cObj {
    u8 unk_00[0x40];
    s32 unk_40;
    u8 unk_44[8];
    s32 unk_4C;
    u8 unk_50[0x4C];
    s32 unk_9C;
    s32 unk_A0;
    s32 unk_A4;
    s32 unk_A8;
    s32 unk_AC;
    u8 unk_B0[8];
    s32 unk_B8;
    s32 unk_BC;
} Func020dbd5cObj;

void func_020dbd5c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Func020dbd5cObj *obj = arg0;
    s32 temp_r2;

    obj->unk_A4 = arg1;
    obj->unk_9C = arg1;
    temp_r2     = arg2 & ~0xFFF;
    obj->unk_AC = arg1;
    obj->unk_A8 = arg1 + temp_r2;
    obj->unk_40 = temp_r2;
    obj->unk_A0 = temp_r2;
    obj->unk_4C = 0;
    obj->unk_B8 = arg3;
    obj->unk_BC = arg4;
}
