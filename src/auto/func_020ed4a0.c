#include "m2c.h"

typedef struct Func020ED4A0Obj {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[4];
    u16 unk_0C;
} Func020ED4A0Obj;

s32 func_020ed4a0(Func020ED4A0Obj *arg0) {
    if (arg0->unk_0C == arg0->unk_04) {
        return 1;
    }
    return 0;
}
