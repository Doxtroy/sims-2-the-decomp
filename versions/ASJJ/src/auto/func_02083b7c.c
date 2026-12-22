/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02064720(void *, M2C_UNK, M2C_UNK);    /* extern */
extern void *data_0213df5c;

void func_02083b7c(void *arg0) {
    if (M2C_FIELD(data_0213df5c, u8 *, 0x2f80) != 0) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x39) = (u8) (M2C_FIELD(arg0, u8 *, 0x39) + 1);
    if (M2C_FIELD(arg0, u8 *, 0x39) != 5) {
        return;
    }
    func_02064720(data_0213df5c, 5, 1);
}
