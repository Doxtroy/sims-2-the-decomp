/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02043230Node {
    s32 unk_00;
    u8 unk_04[8];
    u16 unk_0C;
} Func02043230Node;

typedef struct Func02043230Tree {
    s32 unk_00;
    Func02043230Node unk_04;
} Func02043230Tree;

void *func_020433b8(void *, u16 *, s32, void *);    /* extern */

void func_02043230(Func02043230Node **arg0, Func02043230Tree *arg1, u16 *arg2) {
    Func02043230Node *temp_r0;

    temp_r0 = func_020433b8(arg1, arg2, arg1->unk_04.unk_00, &arg1->unk_04);
    if ((temp_r0 == &arg1->unk_04) || ((u32) *arg2 < (u32) temp_r0->unk_0C)) {
        *arg0 = &arg1->unk_04;
        return;
    }
    *arg0 = temp_r0;
}
