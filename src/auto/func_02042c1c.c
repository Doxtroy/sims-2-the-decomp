/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02042C1CInner {
    u8 unk_00[0x4];
    s32 unk_04;
} Func02042C1CInner;

typedef struct Func02042C1CNode {
    u8 unk_00[0x10];
    Func02042C1CInner *unk_10;
} Func02042C1CNode;

M2C_UNK func_02043230(Func02042C1CNode **, M2C_UNK, s16 *);     /* extern */

void func_02042c1c(M2C_UNK arg0, s16 arg1, s32 arg2) {
    Func02042C1CNode *sp4;
    s16 sp0;

    sp0 = arg1;
    func_02043230(&sp4, arg0, &sp0);
    sp4->unk_10->unk_04 = arg2;
}
