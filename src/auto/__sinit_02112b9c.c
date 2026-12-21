/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02045a3c(M2C_UNK *);                   /* extern */
M2C_UNK func_02111e88(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK data_0213e3c8;
extern M2C_UNK data_0213e3d4;
extern M2C_UNK func_02053464;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112b9c(void) {
    func_02045a3c(&data_0213e3d4);
    func_02111e88(&data_0213e3d4, &func_02053464, &data_0213e3c8);
}
