#include "m2c.h"

typedef struct Func02067980Obj {
    u8 unk_00[0x34];
    s32 unk_34;
} Func02067980Obj;

M2C_UNK func_0206ae6c(s32);                         /* extern */

void func_02067980(void *arg0) {
    Func02067980Obj *obj = arg0;

    func_0206ae6c(obj->unk_34);
}
