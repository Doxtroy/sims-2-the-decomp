/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 data_02131a24;
extern u8 data_0213df5c;
extern "C" s32 func_0207354c(void *, s32);
extern "C" void func_0205f3d8(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 *q;
    u8 *base;
    u8 flag;
    flag = *(u8 *) (&data_02131a24 + arg1);
    if (flag == 0) {
        return;
    }
    base = *(u8 **) &data_0213df5c;
    if (func_0207354c(base + 0x4200, arg1) == 0) {
        return;
    }
    p  = arg0 + 8;
    q  = p + arg1;
    *q = (u8) (*q + (u8) arg2);
    if (*q > 9) {
        *q = 9;
    }
}
