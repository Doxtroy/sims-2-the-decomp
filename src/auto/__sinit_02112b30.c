/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02046384(s8 *, M2C_UNK, M2C_UNK);      /* extern */
extern s8 *data_0213d95c;
extern s8 data_0213d960;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112b30(void) {
    data_0213d95c = &data_0213d960;
    data_0213d960 = 0;
    func_02046384(&data_0213d960 + 2, 0, 0x28);
    func_02046384(&data_0213d960 + 0x2A, 0, 0x20);
    func_02046384(&data_0213d960 + 0x4A, 0, 0xC);
}
