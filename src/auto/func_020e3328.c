#include "m2c.h"
M2C_UNK lbl_020e33ac(M2C_UNK, s32, s32, void *);

typedef struct Func020e3328Obj {
    u8 unk_00[0x10][0x10];
    u32 unk_100[0x10];
    u32 unk_140[0x10];
    s32 unk_180;
} Func020e3328Obj;

void func_020e3328(s32 arg0, M2C_UNK arg1, void *arg2) {
    Func020e3328Obj *obj;
    u32 *var_r4;
    u32 *var_r5;
    u8 *var_r6;
    u32 var_r7;

    obj    = arg2;
    var_r6 = obj->unk_00[0];
    var_r5 = obj->unk_100;
    var_r4 = obj->unk_140;
    var_r7 = 0;
    do {
        lbl_020e33ac(arg1, (s32) var_r4, (s32) var_r5, var_r6);
        var_r7 += 1;
        var_r6 += 0x10;
        var_r5 += 1;
        var_r4 += 1;
    } while (var_r7 < 0x10U);
    lbl_020e33ac(arg1, arg0 + 0x24, arg0 + 0x20, (void *) (arg0 + 0x10));
    obj->unk_180 = 0;
}
