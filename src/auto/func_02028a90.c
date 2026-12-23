/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02028A90Obj {
    u8 unk_00[0x10];
    s8 unk_10;
    s8 unk_11;
} Func02028A90Obj;

M2C_UNK func_02018aa0(void *, M2C_UNK);             /* extern */
M2C_UNK func_02018ad0();                            /* extern */

void *func_02028a90(void *arg0) {
    Func02028A90Obj *obj = arg0;

    func_02018ad0();
    func_02018aa0(obj, 0x30);
    obj->unk_10 = 0;
    obj->unk_11 = 0;
    return obj;
}
