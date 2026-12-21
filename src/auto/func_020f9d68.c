/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020f9d68LockWord {
    u32 unk_00;
    s16 unk_04;
} Func020f9d68LockWord;

s32 func_020fbea0();                                /* extern */
M2C_UNK func_020fbeb4(s32);                         /* extern */
s32 func_020fbecc();                                /* extern */
M2C_UNK func_020fbee0(s32);                         /* extern */
s32 func_020fcdc4(s16, Func020f9d68LockWord *);     /* extern */

s32 func_020f9d68(s16 arg0, Func020f9d68LockWord *arg1, M2C_UNK (*arg2)(), s32 arg3) {
    s32 temp_r0;
    s32 var_r5;

    if (arg3 != 0) {
        var_r5 = func_020fbecc();
    } else {
        var_r5 = func_020fbea0();
    }
    temp_r0 = func_020fcdc4(arg0, arg1);
    if (temp_r0 == 0) {
        if (arg2 != NULL) {
            arg2();
        }
        arg1->unk_04 = arg0;
    }
    if (arg3 != 0) {
        func_020fbee0(var_r5);
    } else {
        func_020fbeb4(var_r5);
    }
    return temp_r0;
}
