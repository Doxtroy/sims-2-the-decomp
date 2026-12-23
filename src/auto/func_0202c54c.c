/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202C54CObj {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 unk_28;
} Func0202C54CObj;

M2C_UNK func_020d4e64(s32, s32);                    /* extern */

void func_0202c54c(void *arg0) {
    Func0202C54CObj *obj = arg0;
    s32 temp_r0;

    temp_r0 = obj->unk_28;
    if (temp_r0 == -1) {
        return;
    }
    func_020d4e64(temp_r0, obj->unk_04 + 0x78);
}
