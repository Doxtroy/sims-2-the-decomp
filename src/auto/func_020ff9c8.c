/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ff9c8Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0x1C];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} Func020ff9c8Obj;

s32 func_020ff188(void *, M2C_UNK);                 /* extern */

s32 func_020ff9c8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Func020ff9c8Obj *obj = arg0;
    obj->unk_08          = arg1;
    obj->unk_34          = arg4;
    obj->unk_2C          = arg2;
    obj->unk_30          = arg3;
    if (func_020ff188(obj, 7) == 0) {
        return 0;
    }
    obj->unk_0C = obj->unk_0C | 0x10;
    obj->unk_0C = obj->unk_0C & ~0x20;
    return 1;
}
