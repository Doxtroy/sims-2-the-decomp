/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02111974(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_02111b30(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK data_02138d68;
extern M2C_UNK data_02138d74;
extern M2C_UNK data_027e0008;
extern M2C_UNK data_027e0014;
extern M2C_UNK func_0201092c;
extern M2C_UNK func_02010950;
extern M2C_UNK func_020459e4;
extern M2C_UNK func_02045a50;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112320(void) {
    func_02111b30(&data_02138d74, 2, 0x34, &func_02045a50, &func_020459e4);
    func_02111974(0, &func_02010950, &data_02138d68);
    func_02111b30(&data_027e0014, 2, 0x34, &func_02045a50, &func_020459e4);
    func_02111974(0, &func_0201092c, &data_027e0008);
}
