/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020300C0Obj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func020300C0Obj;

M2C_UNK func_02018aa0(void *, M2C_UNK);             /* extern */
M2C_UNK func_02018ad0();                            /* extern */

void *func_020300c0(void *arg0) {
    Func020300C0Obj *obj = arg0;

    func_02018ad0();
    func_02018aa0(obj, 0x3B);
    obj->unk_10 = 0;
    return obj;
}
