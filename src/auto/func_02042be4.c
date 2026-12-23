/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02042be4Value {
    u8 unk_00[4];
    s32 unk_04;
} Func02042be4Value;

typedef struct Func02042be4Node {
    u8 unk_00[0x10];
    Func02042be4Value *unk_10;
} Func02042be4Node;

M2C_UNK func_02043230(void **, M2C_UNK, s16 *);     /* extern */

s32 func_02042be4(M2C_UNK arg0, s16 arg1) {
    void *sp4;
    s16 sp0;

    sp0 = arg1;
    func_02043230(&sp4, arg0, &sp0);
    return ((Func02042be4Node *) sp4)->unk_10->unk_04;
}
