#include "m2c.h"

typedef struct Func020ECF60Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020ECF60Obj;

M2C_UNK func_020ec758(s32);                         /* extern */

void func_020ecf60(void *arg0) {
    Func020ECF60Obj *obj = arg0;

    func_020ec758(obj->unk_04);
}
