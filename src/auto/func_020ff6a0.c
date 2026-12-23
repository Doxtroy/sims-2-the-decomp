/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020FF6A0Obj {
    u8 unk_00[0x1C];
    s32 unk_1C;
} Func020FF6A0Obj;

M2C_UNK func_020fcc70(M2C_UNK, s32, M2C_UNK);       /* extern */

s32 func_020ff6a0(void *arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3) {
    Func020FF6A0Obj *obj = arg0;

    func_020fcc70(arg1, obj->unk_1C + arg2, arg3);
    return 0;
}
