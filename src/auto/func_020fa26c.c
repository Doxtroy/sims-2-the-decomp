/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fa26cObj {
    u8 unk_00[0x64];
    s32 unk_64;
} Func020fa26cObj;

M2C_UNK func_020fa160();                            /* extern */
s32 func_020fbea0();                                /* extern */
M2C_UNK func_020fbeb4(s32);                         /* extern */

void func_020fa26c(Func020fa26cObj *arg0) {
    s32 temp_r4;

    temp_r4      = func_020fbea0();
    arg0->unk_64 = 1;
    func_020fa160();
    func_020fbeb4(temp_r4);
}
