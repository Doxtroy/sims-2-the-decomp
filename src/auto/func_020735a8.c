/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020735A8Obj {
    u8 unk_000[0x210];
    s32 unk_210[2];
} Func020735A8Obj;

s32 func_020735a8(s32 arg0, s32 arg1) {
    Func020735A8Obj *obj = (Func020735A8Obj *) arg0;
    s32 var_r0;

    var_r0 = 1;
    if (!((1 << (arg1 & 0x1F)) & obj->unk_210[arg1 >> 5])) {
        var_r0 = 0;
    }
    return var_r0;
}
