/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02046398(s8 *, M2C_UNK, M2C_UNK);      /* extern */
extern s8 *data_0213d43c;
extern s8 data_0213d440;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211261c(void) {
    data_0213d43c = &data_0213d440;
    data_0213d440 = 0;
    func_02046398(&data_0213d440 + 2, 0, 0x28);
    func_02046398(&data_0213d440 + 0x2A, 0, 0x20);
    func_02046398(&data_0213d440 + 0x4A, 0, 0xC);
}
