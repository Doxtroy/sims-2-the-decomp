/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0207355CObj {
    u8 unk_000[0x218];
    s32 unk_218[2];
} Func0207355CObj;

s32 func_0207355c(s32 arg0, s32 arg1) {
    Func0207355CObj *obj = (Func0207355CObj *) arg0;
    s32 var_r0;

    var_r0 = 1;
    if (!((1 << (arg1 & 0x1F)) & obj->unk_218[arg1 >> 5])) {
        var_r0 = 0;
    }
    return var_r0;
}
