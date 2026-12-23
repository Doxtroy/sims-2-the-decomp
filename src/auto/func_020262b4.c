/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020262b4Obj {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[0xB];
    s8 unk_13;
} Func020262b4Obj;

M2C_UNK func_0200ad3c(s32);                         /* extern */

void func_020262b4(void *arg0) {
    Func020262b4Obj *obj = arg0;

    func_0200ad3c(obj->unk_04);
    obj->unk_13 = 1;
}
