/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0203D674Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func0203D674Obj;

M2C_UNK func_0204681c();                            /* extern */

void *func_0203d674(void *arg0) {
    Func0203D674Obj *obj = arg0;

    if (obj->unk_08 != 0) {
        func_0204681c();
        obj->unk_08 = 0;
    }
    obj->unk_00 = 0;
    obj->unk_04 = 0;
    return obj;
}
