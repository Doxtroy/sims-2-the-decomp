/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200E9D0Obj {
    /* 0x000 */ u8 unk_00[0x232];
    /* 0x232 */ u16 unk_232;
} Func0200E9D0Obj;

M2C_UNK func_0200dc20(void *, M2C_UNK, s32);

void func_0200e9d0(void *arg0, u16 arg1, s32 arg2) {
    Func0200E9D0Obj *obj = arg0;

    if ((arg2 == 0) && (obj->unk_232 == arg1)) {
        return;
    }
    obj->unk_232 = arg1;
    func_0200dc20(obj, 1, 0x796);
}
