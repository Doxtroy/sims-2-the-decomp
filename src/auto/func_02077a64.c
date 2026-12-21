/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02046384();       /* extern */

typedef struct Func02077a64Obj {
    s8 unk_00;
    u8 unk_01[0x22];
    s8 unk_23;
    s8 unk_24;
} Func02077a64Obj;

void func_02077a64(void *arg0) {
    Func02077a64Obj *o = (Func02077a64Obj *) arg0;

    func_02046384(o->unk_01, 0, 0x22);
    o->unk_23 = 0;
    o->unk_24 = 0;
    o->unk_00 = 0;
}
