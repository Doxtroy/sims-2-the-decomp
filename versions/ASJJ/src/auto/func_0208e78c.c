/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02050970(u16);                         /* extern */
M2C_UNK func_0208b224(M2C_UNK, M2C_UNK);            /* extern */
extern void *data_0213df5c;

void func_0208e78c(M2C_UNK arg0, M2C_UNK arg1) {
    func_02050970(M2C_FIELD(data_0213df5c, u16 *, 0x41f4));
    func_0208b224(arg0, arg1);
}
