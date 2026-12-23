#include "m2c.h"

typedef struct Func02077A48Obj {
    s8 unk_00;
    u8 unk_01[0x22];
} Func02077A48Obj;

s32 func_02077a48(s32 arg0, s32 arg1) {
    Func02077A48Obj *obj = (Func02077A48Obj *) arg0;

    if ((obj->unk_01[arg1] & 1) == 1) {
        return 1;
    }
    return 0;
}
