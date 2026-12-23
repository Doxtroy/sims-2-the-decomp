/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_020646f8(void *, s32);
s32 func_0207354c(void *, s32);
s32 func_02073598(void *, s32);
u16 *func_02073f54(s32);
extern u8 *data_0213df5c;

void func_ov001_021496ac(void *arg0) {
    u8 *a = (u8 *) arg0;
    s32 i;
    s32 *cnt;
    s32 idx;
    s32 n;

    *(s32 *) (a + 0x40) = 0;
    if (func_020646f8(data_0213df5c, 9) != 0 && func_0207354c(data_0213df5c + 0x4200, 4) == 0) {
        idx                           = *(s32 *) (a + 0x40);
        *(s32 *) (a + 0x40)           = idx + 1;
        *(s32 *) (a + 0x4C + idx * 4) = 4;
        return;
    }
    if (func_020646f8(data_0213df5c, 0x13) == 0) {
        return;
    }
    i = 0;
    do {
        if (func_02073f54(i)[0] != 0 && func_02073598(data_0213df5c + 0x4200, i) != 0 &&
            func_0207354c(data_0213df5c + 0x4200, i) == 0 &&
            *((s32 *) (data_0213df5c + 0x4008) + i + 0x106) < *(s32 *) (data_0213df5c + 0x4008 + 0x80C)) {
            cnt                           = (s32 *) (a + 0x40);
            n                             = *cnt;
            idx                           = *(s32 *) (a + 0x40);
            *cnt                          = n + 1;
            *(s32 *) (a + 0x4C + idx * 4) = i;
        }
        i++;
    } while (i < 0x21);
}
