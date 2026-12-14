/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_020444f8(u16);                         /* extern */
s32 func_020445a0(u16);                             /* extern */
s32 func_02046490();                                /* extern */
M2C_UNK func_020ee878(s32, s32, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK func_020f0d40(s32, s32);                    /* extern */
s32 func_020f0d4c(s32, s32, M2C_UNK);               /* extern */
s32 func_020f1284(s32, M2C_UNK);                    /* extern */

typedef struct Func020b8e94Obj {
    union {
        s32 s;
        u32 u;
    } unk_00;
    u16 unk_04;
} Func020b8e94Obj;

void func_020b8e94(void *arg0, u16 arg1, M2C_UNK arg2, s32 arg3) {
    Func020b8e94Obj *obj = arg0;
    s32 temp_r4;

    if ((arg3 != 1) && (obj->unk_00.u != 0)) {
        func_020f0d40(func_02046490(), obj->unk_00.s);
        func_020444f8(obj->unk_04);
        obj->unk_00.s = 0;
    }
    obj->unk_04   = arg1;
    temp_r4       = func_020f1284(func_020445a0(arg1), 0);
    obj->unk_00.s = func_020f0d4c(func_02046490(), temp_r4, arg2);
    func_020ee878(obj->unk_00.s, temp_r4, arg2, 0);
}
