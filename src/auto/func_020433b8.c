#include "m2c.h"

typedef struct Func020433b8Node {
    struct Func020433b8Node *unk_00;
    struct Func020433b8Node *unk_04;
    u8 unk_08[0x4];
    u16 unk_0C;
} Func020433b8Node;

void *func_020433b8(s32 arg0, u16 *arg1, void *arg2, void *arg3) {
    Func020433b8Node *var_r2;
    void *var_r3;

    var_r2 = arg2;
    var_r3 = arg3;
    if (var_r2 != NULL) {
        do {
            if ((u32) var_r2->unk_0C >= (u32) *arg1) {
                var_r3 = var_r2;
                var_r2 = var_r2->unk_00;
            } else {
                var_r2 = var_r2->unk_04;
            }
        } while (var_r2 != NULL);
    }
    return var_r3;
}
