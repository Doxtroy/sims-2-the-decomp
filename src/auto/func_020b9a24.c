/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020b9a24Obj {
    u8 unk_00[0x68];
    s32 unk_68;
    u8 unk_6C[0x40];
    u16 unk_AC;
    s16 unk_AE;
} Func020b9a24Obj;

M2C_UNK func_020bd700();                            /* extern */

void func_020b9a24(Func020b9a24Obj *arg0, s32 arg1, s32 arg2, s16 arg3) {
    func_020bd700();
    arg0->unk_AE = arg3;
    arg0->unk_68 = arg2;
    arg0->unk_AC |= 0x10;
}
