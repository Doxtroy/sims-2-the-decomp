#include "m2c.h"

typedef struct Func020fe298Obj {
    u8 unk_00[0x1C];
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} Func020fe298Obj;

s32 func_020fe298(Func020fe298Obj *arg0) {
    arg0->unk_20 = arg0->unk_2C;
    arg0->unk_28 = arg0->unk_2C;
    arg0->unk_24 = arg0->unk_30;
    arg0->unk_1C = arg0->unk_34;
    return 0;
}
