/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200FAB0Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
} Func0200FAB0Obj;

M2C_UNK func_0200f1cc();                            /* extern */
M2C_UNK func_0200f6b4();                            /* extern */

void func_0200fab0(void *arg0, s32 arg1) {
    Func0200FAB0Obj *obj = arg0;

    if (obj->unk_0A == 0x39) {
        func_0200f6b4(obj, arg1);
        return;
    }
    func_0200f1cc(obj, arg1);
}
