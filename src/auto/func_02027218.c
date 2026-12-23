/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02027218Obj {
    u8 unk_00[0x28];
    s32 unk_28;
} Func02027218Obj;

M2C_UNK func_020b0c84();                            /* extern */

void func_02027218(void *arg0) {
    Func02027218Obj *obj = arg0;

    if (obj->unk_28 == 0) {
        return;
    }
    func_020b0c84();
}
