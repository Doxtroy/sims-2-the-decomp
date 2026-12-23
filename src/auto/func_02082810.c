/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02082810Obj {
    u8 unk_00[0x18];
    u16 unk_18;
} Func02082810Obj;

M2C_UNK func_02052258(s32);                         /* extern */

void func_02082810(void *arg0) {
    Func02082810Obj *obj = arg0;

    func_02052258(obj->unk_18 + 0x143);
}
