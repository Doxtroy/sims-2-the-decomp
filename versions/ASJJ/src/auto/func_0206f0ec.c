/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02018450(s32, s32, M2C_UNK, M2C_UNK, s32); /* extern */
s32 func_02018570(s32 *);                           /* extern */
M2C_UNK func_02050984(s32, M2C_UNK);                /* extern */
s32 func_020524a8(s32);                             /* extern */
s32 func_020646f8(s32, M2C_UNK);                    /* extern */
s32 func_020733e0(s32);                             /* extern */
extern s32 data_0213df5c;

void func_0206f0ec(void *arg0) {
    s32 sp4;
    s32 var_r0;

    if (func_020646f8(data_0213df5c, 0x11) == 0) {
        M2C_FIELD(arg0, s32 *, 0x4EC) = 0;
        M2C_FIELD(arg0, s32 *, 0x4F0) = 0;
        return;
    }
    if (func_020733e0(data_0213df5c + 0x4200) == 0x64) {
        var_r0 = func_020524a8(0x733);
    } else {
        var_r0 = func_020524a8(0x731);
    }
    sp4                           = var_r0;
    M2C_FIELD(arg0, s32 *, 0x4EC) = func_02018570(&sp4);
    func_02018450(M2C_FIELD(arg0, s32 *, 0x4EC), sp4, 0x2F, 0xAD, 0);
    func_02050984(func_020733e0(data_0213df5c + 0x4200), 0);
    sp4                           = func_020524a8(0x732);
    M2C_FIELD(arg0, s32 *, 0x4F0) = func_02018570(&sp4);
    sp4                           = func_020524a8(0x732);
    func_02018450(M2C_FIELD(arg0, s32 *, 0x4F0), sp4, 0xF6, 0xAD, 2);
}
