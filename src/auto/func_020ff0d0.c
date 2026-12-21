/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_020fcbdc(void *, M2C_UNK, M2C_UNK);    /* extern */

typedef struct Func020FF0D0Obj {
    u8 unk_00[0xC];
    s16 unk_0C;
    s16 unk_0E;
} Func020FF0D0Obj;

void func_020ff0d0(void *arg0) {
    Func020FF0D0Obj *obj = arg0;

    func_020fcbdc(arg0, 0, 0x50);
    obj->unk_0C = 0;
    obj->unk_0E = 0;
}
