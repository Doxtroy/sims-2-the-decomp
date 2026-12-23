/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206E420Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    s32 unk_90;
} Func0206E420Obj;

M2C_UNK func_0206c7a4(s32, u16);                    /* extern */
M2C_UNK func_020d59bc(s32);                         /* extern */

void func_0206e420(void *arg0) {
    Func0206E420Obj *obj = arg0;

    func_020d59bc(0x16A);
    func_0206c7a4(obj->unk_90, obj->unk_0A);
}
