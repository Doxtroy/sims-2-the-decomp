/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02029CF4Obj {
    u8 unk_00[0x10];
    s8 unk_10;
} Func02029CF4Obj;

M2C_UNK func_02018aa0(void *, M2C_UNK);             /* extern */
M2C_UNK func_02018ad0(void *);                      /* extern */

void *func_02029cf4(void *arg0) {
    Func02029CF4Obj *obj = arg0;

    func_02018ad0(obj);
    func_02018aa0(obj, 0x31);
    obj->unk_10 = 0xA;
    return obj;
}
