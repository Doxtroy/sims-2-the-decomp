#include "m2c.h"

typedef struct Func020DB788Obj {
    u8 unk_00[0x78];
    s32 unk_78;
    u8 unk_7C[0xC];
    s32 unk_88;
    s32 unk_8C;
    s32 unk_90;
} Func020DB788Obj;

M2C_UNK func_020fd3a0(s32, M2C_UNK, s32, M2C_UNK);  /* extern */
s32 func_020fd6f4();                                /* extern */
M2C_UNK func_020fd7c4(s32);                         /* extern */
M2C_UNK func_020fd854(M2C_UNK);                     /* extern */

void func_020db788(void *arg0) {
    Func020DB788Obj *obj = arg0;
    s32 temp_r4;
    s32 var_r0;

    var_r0 = 1 << obj->unk_88;
    if (obj->unk_78 == 2) {
        var_r0 |= 1 << obj->unk_8C;
    }
    func_020fd3a0(var_r0, 0, 1 << obj->unk_90, 0);
    temp_r4 = func_020fd6f4();
    func_020fd854(1);
    func_020fd7c4(temp_r4);
}
