/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020BD778Obj {
    s8 unk_00;
    s8 unk_01;
    u8 unk_02[0x56];
    u8 unk_58[1];
} Func020BD778Obj;

M2C_UNK func_020bc448(void *);                      /* extern */

Func020BD778Obj *func_020bd778(Func020BD778Obj *arg0) {
    arg0->unk_00 = 0;
    arg0->unk_01 = 0;
    func_020bc448(arg0->unk_58);
    return arg0;
}
