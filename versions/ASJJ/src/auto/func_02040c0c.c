/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02052a10(s32, u8);                     /* extern */
M2C_UNK func_02083c90(void *, u8);                  /* extern */
extern void *data_0213df5c;

void func_02040c0c(void *arg0, void *arg1) {
    u8 var_r4;

    var_r4 = M2C_FIELD(arg1, u8 *, 1);
    if ((s32) M2C_FIELD(data_0213df5c, s32 *, 0x2164) >= 6) {
        var_r4 = M2C_FIELD(arg1, u8 *, 2);
    } else {
        func_02083c90(data_0213df5c + 0x18, M2C_FIELD(arg1, u8 *, 0));
    }
    func_02052a10(M2C_FIELD(arg0, s32 *, 4) + 0x24, var_r4);
}
