#include "m2c.h"

typedef struct Func020826E4Obj {
    u8 unk_00[0x20];
    s32 unk_20;
} Func020826E4Obj;

void func_020826e4(s32 *arg0, void *arg1) {
    Func020826E4Obj *obj = (Func020826E4Obj *) arg1;

    *arg0 = obj->unk_20;
}
