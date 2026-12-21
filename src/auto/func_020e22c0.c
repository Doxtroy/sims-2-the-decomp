/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020e22c0Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} Func020e22c0Obj;

s32 func_020e23ac(M2C_UNK, u32, M2C_UNK, M2C_UNK);  /* extern */

void func_020e22c0(void *arg0, u32 arg1) {
    Func020e22c0Obj *obj = arg0;

    obj->unk_00 = func_020e23ac(0x200, arg1, 4, 1);
    obj->unk_04 = func_020e23ac(0x200, arg1 >> 1, 4, 1);
    obj->unk_08 = func_020e23ac(0x200, arg1, 8, 0x40);
    obj->unk_0C = func_020e23ac(0x200, arg1, 8, 8);
    obj->unk_10 = func_020e23ac(0x200, arg1, 5, 1);
    obj->unk_14 = func_020e23ac(0x200, arg1, 5, 1);
    obj->unk_18 = func_020e23ac(0x200, arg1, 0xB, 1);
    obj->unk_1C = func_020e23ac(0x200, arg1, 0xB, 1);
    obj->unk_20 = func_020e23ac(0x200, arg1, 4, 0x30);
}
