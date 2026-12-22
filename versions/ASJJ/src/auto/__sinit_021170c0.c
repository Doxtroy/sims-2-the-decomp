/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02111b30(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, s32); /* extern */
extern s32 data_027e14a4;
extern s32 data_027e14a8;
extern M2C_UNK data_027e14ac;
extern M2C_UNK func_020d96f0;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021170c0(void) {
    data_027e14a8 = 0x2000;
    data_027e14a4 = 8;
    func_02111b30(&data_027e14ac, 0x28, 0x3C, &func_020d96f0, 0);
}
