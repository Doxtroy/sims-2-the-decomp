/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK func_020f6604(M2C_UNK);                     /* extern */
M2C_UNK _Z24EnableSpecificInterruptsj(M2C_UNK);                     /* extern */
M2C_UNK func_020f9b40(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_020fbe8c(M2C_UNK, u16);                /* extern */

typedef struct Func02048368Obj {
    u8 unk_00[0x28];
    s32 unk_28;
    s32 unk_2C;
    s8 unk_30;
} Func02048368Obj;

void func_02048368(void *arg0, M2C_UNK arg1) {
    Func02048368Obj *obj = arg0;
    u16 temp_r1;

    obj->unk_30   = 1;
    data_027e10fc = obj->unk_28;
    data_027e1100 = obj->unk_2C;
    func_020f6604(1);
    func_020f9b40(2, arg1);
    _Z24EnableSpecificInterruptsj(2);
    temp_r1             = *(u16 *) 0x04000208;
    *(u16 *) 0x04000208 = 1;
    func_020fbe8c(1, temp_r1);
    *(u16 *) 0x04000004 |= 0x10;
}
