/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02046858(s32);                         /* extern */
s32 func_020c40dc();                                /* extern */
M2C_UNK func_020c6d3c();                            /* extern */
M2C_UNK func_020c7c4c();                            /* extern */
extern void *data_0213df5c;

void func_020c99a8(void) {
    if (M2C_FIELD(data_0213df5c, s32 *, 0x47a4) == 0) {
        return;
    }
    func_020c6d3c();
    if (func_020c40dc() == 0) {
        func_020c7c4c();
        do {

        } while (func_020c40dc() == 0);
    }
    func_02046858(M2C_FIELD(data_0213df5c, s32 *, 0x47a4));
    M2C_FIELD(data_0213df5c, s32 *, 0x47a4) = 0;
}
