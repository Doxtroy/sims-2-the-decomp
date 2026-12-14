/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ed7a4Node {
    s32 unk_00;
    s32 unk_04;
    struct Func020ed7a4Node *unk_08;
    struct Func020ed7a4Node *unk_0C;
} Func020ed7a4Node;

s32 func_020ed7a4(void **arg0, void **arg1, s32 arg2, s32 arg3) {
    Func020ed7a4Node *temp_lr;
    Func020ed7a4Node *temp_r1;

    temp_lr = *arg1;
    if (temp_lr != NULL) {
        *arg1 = temp_lr->unk_0C;
    }
    if (temp_lr != NULL) {
        temp_lr->unk_00 = arg2;
        temp_lr->unk_04 = arg3;
        temp_lr->unk_08 = 0;
        temp_lr->unk_0C = NULL;
        temp_r1         = *arg0;
        if (temp_r1 != NULL) {
            temp_r1->unk_08 = temp_lr;
        }
        temp_lr->unk_0C = *arg0;
        temp_lr->unk_08 = 0;
        *arg0           = temp_lr;
        return 1;
    }
    return 0;
}
