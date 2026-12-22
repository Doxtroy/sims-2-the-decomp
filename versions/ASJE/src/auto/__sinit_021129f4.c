/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_0204630c(s8 *, M2C_UNK, M2C_UNK);      /* extern */
extern s8 *data_0213d81c;
extern s8 data_0213d820;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021129f4(void) {
    data_0213d81c = &data_0213d820;
    data_0213d820 = 0;
    func_0204630c(&data_0213d820 + 2, 0, 0x28);
    func_0204630c(&data_0213d820 + 0x2A, 0, 0x20);
    func_0204630c(&data_0213d820 + 0x4A, 0, 0xC);
}
