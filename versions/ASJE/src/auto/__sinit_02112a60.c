/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_020459c4(M2C_UNK *);                   /* extern */
M2C_UNK func_02111d4c(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK data_0213e288;
extern M2C_UNK data_0213e294;
extern M2C_UNK func_020533ec;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112a60(void) {
    func_020459c4(&data_0213e294);
    func_02111d4c(&data_0213e294, &func_020533ec, &data_0213e288);
}
