/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02038A5CObj {
    u8 unk_00[0x10];
    s32 unk_10;
    s8 unk_14;
} Func02038A5CObj;

M2C_UNK func_02018aa0(void *, M2C_UNK);             /* extern */
M2C_UNK func_02018ad0();                            /* extern */

void *func_02038a5c(void *arg0) {
    Func02038A5CObj *obj = arg0;

    func_02018ad0();
    func_02018aa0(obj, 0x20);
    obj->unk_10 = 0;
    obj->unk_14 = 2;
    return obj;
}
