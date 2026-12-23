/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func021070A4Obj {
    s32 unk_00;
    s32 unk_04;
} Func021070A4Obj;

M2C_UNK func_020f9be4();                            /* extern */
M2C_UNK func_020fbeb4(s32);                         /* extern */

void func_021070a4(s32 arg0, void *arg1) {
    Func021070A4Obj *obj = arg1;

    if (obj->unk_00 == 0) {
        func_020f9be4(arg0);
    }
    func_020fbeb4(obj->unk_04);
}
