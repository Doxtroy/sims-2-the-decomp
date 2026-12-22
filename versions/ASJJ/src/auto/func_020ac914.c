/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02046858(void *);                      /* extern */
M2C_UNK func_02046a6c(void *);                      /* extern */
M2C_UNK func_02089c40(void *);                      /* extern */
extern M2C_UNK data_0212f4c4;
extern M2C_UNK data_02134a8c;
extern M2C_UNK data_02134aac;

void *func_020ac914(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0)    = &data_02134a8c;
    M2C_FIELD(arg0, M2C_UNK **, 0x24) = &data_02134aac;
    func_02046a6c(arg0 + 0x104);
    func_02089c40(arg0 + 0x2C);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_0212f4c4;
    func_02046858(arg0);
    return arg0;
}
