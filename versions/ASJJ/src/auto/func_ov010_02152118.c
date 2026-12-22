/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_ov010_0215292c;
extern u8 data_ov010_02152a00;
void func_02046b38(void *, s32, s32, s32, s32);

void *func_ov010_02152118(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_02046b38(arg0, 30, arg1, arg2, arg3);
    *(u8 **) arg0 = &data_ov010_0215292c;
    if (arg1 == 1) {
        data_ov010_02152a00    = (u8) arg2;
        *((u8 *) arg0 + 0x227) = (u8) arg3;
    } else {
        data_ov010_02152a00 = 0;
    }
    return arg0;
}
