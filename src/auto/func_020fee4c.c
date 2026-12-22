#include "m2c.h"

typedef struct Func020FEE4CObj {
    u8 unk_00[0x48];
    s32 unk_48;
    s32 unk_4C;
} Func020FEE4CObj;

void func_020fee4c(void *arg0, s32 arg1, s32 arg2) {
    Func020FEE4CObj *obj = arg0;
    s32 var_r1;
    s32 var_r2;

    var_r1 = arg1;
    var_r2 = arg2;
    if (var_r2 == 0) {
        var_r1 = 0;
    } else if (var_r1 == 0) {
        var_r2 = 0;
    }
    obj->unk_48 = var_r1;
    obj->unk_4C = var_r2;
}
