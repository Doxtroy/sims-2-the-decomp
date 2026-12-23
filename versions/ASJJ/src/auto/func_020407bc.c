/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02052800(s32, u8);
M2C_UNK func_02052a10(s32, u8);
s32 func_02077880(s32);
extern s32 data_0213df5c;

void func_020407bc(void *arg0, void *arg1) {
    u8 var_r5;
    u8 var_r4;
    var_r5 = *(u8 *) ((u8 *) arg1 + 3);
    var_r4 = *(u8 *) ((u8 *) arg1 + 4);
    if (func_02077880(data_0213df5c + 0x2f80) != 0) {
        var_r5 = *(u8 *) ((u8 *) arg1 + 1);
        var_r4 = *(u8 *) ((u8 *) arg1 + 2);
    }
    func_02052800(*(s32 *) ((u8 *) arg0 + 4) + 0x24, var_r5);
    func_02052a10(*(s32 *) ((u8 *) arg0 + 4) + 0x24, var_r4);
}
