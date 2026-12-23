/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020530F8Obj {
    u8 unk_00[8];
    s32 unk_08; /* handle released by func_0204681c */
    s32 unk_0C;
} Func020530F8Obj;

M2C_UNK func_0204681c(s32);                         /* extern */

void *func_020530f8(void *arg0) {
    Func020530F8Obj *obj = arg0;

    if (obj->unk_08 != 0) {
        func_0204681c(obj->unk_08);
        obj->unk_08 = 0;
        obj->unk_0C = 0;
    }
    return obj;
}
