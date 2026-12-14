/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ecf70Obj {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} Func020ecf70Obj;

M2C_UNK func_020ec920(s32, M2C_UNK, s32);           /* extern */

void func_020ecf70(Func020ecf70Obj *arg0, M2C_UNK arg1) {
    func_020ec920(arg0->unk_04, arg1, arg0->unk_08);
}
