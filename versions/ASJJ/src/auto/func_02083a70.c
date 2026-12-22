/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 func_020f59a4(s32, s32, s32);
extern M2C_UNK data_02121904;

void func_02083a70(s32 *arg0, u8 *arg1) {
    volatile s32 tmp[2];
    s32 v;

    v      = ((s32 *) &data_02121904)[*(s32 *) (arg1 + 0x5c)] << 12;
    tmp[0] = v;
    tmp[1] = v;
    *arg0  = func_020f59a4(*(s32 *) (arg1 + 0x60) << 12, v, v);
}
