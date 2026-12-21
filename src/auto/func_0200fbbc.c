/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK func_0200b5a8();                            /* extern */
M2C_UNK func_0200dfd0(M2C_UNK, void *);             /* extern */
M2C_UNK func_020b9030(void *);                      /* extern */

typedef struct Func0200fbbcObj {
    void *unk_00;
    u8 unk_04[0x148];
    u8 unk_14C[0xD4];
    u8 unk_220[0x18];
    s32 unk_238;
} Func0200fbbcObj;

void *func_0200fbbc(void *arg0, M2C_UNK arg1) {
    Func0200fbbcObj *obj = arg0;

    func_0200b5a8();
    obj->unk_00  = &data_0212fc30;
    obj->unk_238 = 0x80000000;
    func_0200dfd0(arg1, obj->unk_220);
    func_020b9030(obj->unk_14C);
    return arg0;
}
