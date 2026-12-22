/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02045a3c();                         /* extern */

typedef struct Func0209B724Obj {
    u8 unk_00[0x34];
    u8 unk_34[0x34];
    s8 unk_68;
} Func0209B724Obj;

void *func_0209b724(void *arg0) {
    Func0209B724Obj *obj = arg0;

    func_02045a3c(obj);
    func_02045a3c(obj->unk_34);
    obj->unk_68 = 0;
    return obj;
}
