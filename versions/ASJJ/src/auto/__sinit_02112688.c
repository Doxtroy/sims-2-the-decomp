/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02045a50(M2C_UNK *);                   /* extern */
M2C_UNK func_02111974(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK data_0213def0;
extern M2C_UNK data_0213defc;
extern M2C_UNK func_02053674;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112688(void) {
    func_02045a50(&data_0213defc);
    func_02111974(&data_0213defc, &func_02053674, &data_0213def0);
}
