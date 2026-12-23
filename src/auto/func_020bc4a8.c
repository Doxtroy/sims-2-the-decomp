#include "m2c.h"

typedef struct Func020BC4A8Obj {
    s32 unk_00;
    s16 unk_04;
} Func020BC4A8Obj;

s32 func_020bc4a8(void *arg0, s32 arg1, s16 arg2) {
    Func020BC4A8Obj *obj = (Func020BC4A8Obj *) arg0;

    obj->unk_00 = arg1;
    obj->unk_04 = arg2;
    return 1;
}
