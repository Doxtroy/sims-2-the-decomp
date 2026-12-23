/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200ea28Obj {
    u8 unk_000[0x236];
    u16 unk_236;
} Func0200ea28Obj;

M2C_UNK func_0200dc20(void *, M2C_UNK, s32);        /* extern */

void func_0200ea28(void *arg0, u16 arg1, s32 arg2) {
    Func0200ea28Obj *obj = arg0;

    if ((arg2 == 0) && (obj->unk_236 == arg1)) {
        return;
    }
    obj->unk_236 = arg1;
    func_0200dc20(obj, 0, 0x607);
}
