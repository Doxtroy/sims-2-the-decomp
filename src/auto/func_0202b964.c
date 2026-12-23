/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202B964Obj {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 unk_28;
} Func0202B964Obj;

M2C_UNK func_020d4e64(s32, s32);                    /* extern */

void func_0202b964(void *arg0) {
    Func0202B964Obj *obj = arg0;
    s32 temp_r0;

    temp_r0 = obj->unk_28;
    if (temp_r0 == -1) {
        return;
    }
    func_020d4e64(temp_r0, obj->unk_04 + 0x78);
}
