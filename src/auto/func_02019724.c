/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02019724Obj {
    u8 unk_00[0x4];
    s32 unk_04;
    u8 unk_08[0x20];
    s32 unk_28;
} Func02019724Obj;

M2C_UNK func_02011080(s32, s32, M2C_UNK);           /* extern */

void func_02019724(void *arg0) {
    Func02019724Obj *obj = arg0;
    s32 temp_r1;

    temp_r1 = obj->unk_28;
    if (temp_r1 == 0) {
        return;
    }
    func_02011080(obj->unk_04, temp_r1, 0);
}
