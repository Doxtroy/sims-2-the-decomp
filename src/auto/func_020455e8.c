#include "m2c.h"

typedef struct Func020455E8Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020455E8Obj;

s32 func_020455e8(void *arg0, void *arg1, s32 arg2) {
    s32 var_r1;

    var_r1 = ((Func020455E8Obj *) arg1)->unk_04;
    if ((arg2 != 0) && (var_r1 == 0)) {
        var_r1 = ((Func020455E8Obj *) arg0)->unk_04;
    }
    return var_r1;
}
