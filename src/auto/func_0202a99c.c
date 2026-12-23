/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202A99CObj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0202A99CObj;

M2C_UNK func_02018aa0(void *, M2C_UNK);             /* extern */
M2C_UNK func_02018ad0(void *);                      /* extern */

void *func_0202a99c(void *arg0) {
    Func0202A99CObj *obj = arg0;

    func_02018ad0(obj);
    func_02018aa0(obj, 0xF);
    obj->unk_10 = 0;
    return obj;
}
