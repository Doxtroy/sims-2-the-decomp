/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fe0f0Shared {
    u8 unk_000[0x388];
    s32 unk_388[30];
} Func020fe0f0Shared;

s32 func_020fe0f0(s32 arg0, s32 arg1) {
    Func020fe0f0Shared *work = (Func020fe0f0Shared *) 0x027FFC00;
    s32 var_r3;

    var_r3 = 1;
    if (!((1 << arg0) & work->unk_388[arg1])) {
        var_r3 = 0;
    }
    return var_r3;
}
