/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ff8b4Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func020ff8b4Obj;

s32 func_020ff188(void *, M2C_UNK);                 /* extern */

s32 func_020ff8b4(Func020ff8b4Obj *arg0) {
    if (func_020ff188(arg0, 8) == 0) {
        return 0;
    }
    arg0->unk_08 = 0;
    arg0->unk_10 = 0xE;
    arg0->unk_0C = arg0->unk_0C & ~0x30;
    return 1;
}
