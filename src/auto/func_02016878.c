/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s16 func_02050014(M2C_UNK, u16, u32);               /* extern */

typedef struct Func02016878Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    u8 unk_14[0x30];
    u16 unk_44;
    s16 unk_46;
} Func02016878Obj;

void func_02016878(Func02016878Obj *arg0, M2C_UNK arg1) {
    arg0->unk_46 = func_02050014(arg1, arg0->unk_44, (u32) (arg0->unk_10 << 0x12) >> 0x1F);
}
