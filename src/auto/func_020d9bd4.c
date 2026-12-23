/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020D9BD4Obj {
    u16 unk_00;
    u8 unk_02[2];
    s32 unk_04;
} Func020D9BD4Obj;

M2C_UNK func_020444f8(u16);                         /* extern */

void *func_020d9bd4(void *arg0) {
    Func020D9BD4Obj *obj = arg0;

    func_020444f8(obj->unk_00);
    obj->unk_00 = 0xFFFF;
    obj->unk_04 = 0;
    return obj;
}
