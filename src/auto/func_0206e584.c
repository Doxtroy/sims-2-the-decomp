/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206E584Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    s32 unk_90;
    s32 unk_94;
} Func0206E584Obj;

M2C_UNK func_020165bc(void *, M2C_UNK);             /* extern */
M2C_UNK func_0206f24c(s32, u16);                    /* extern */

void func_0206e584(void *arg0) {
    Func0206E584Obj *obj = arg0;

    func_020165bc(obj, 1);
    func_0206f24c(obj->unk_90, obj->unk_0A);
    obj->unk_94 = 0xA;
}
