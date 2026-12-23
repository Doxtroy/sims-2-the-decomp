/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02064644Obj {
    u8 unk_0000[0x4814];
    s32 unk_4814[1]; /* bit flags, 32 per word; real length unknown */
} Func02064644Obj;

s32 func_02064644(s32 arg0, s32 arg1) {
    Func02064644Obj *obj = (Func02064644Obj *) arg0;
    s32 var_r0;

    var_r0 = 1;
    if (!((1 << (arg1 & 0x1F)) & obj->unk_4814[arg1 >> 5])) {
        var_r0 = 0;
    }
    return var_r0;
}
