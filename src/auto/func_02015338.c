#include "m2c.h"

typedef struct Func02015338Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func02015338Obj;

void func_02015338(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    Func02015338Obj *obj = (Func02015338Obj *) arg0;

    obj->unk_00 = *arg1;
    obj->unk_04 = *arg2;
    obj->unk_08 = *arg3;
}
