/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02111e88(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_02112044(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK data_02139288;
extern M2C_UNK data_02139294;
extern M2C_UNK data_027e0008;
extern M2C_UNK data_027e0014;
extern M2C_UNK func_0201092c;
extern M2C_UNK func_02010950;
extern M2C_UNK func_020459d0;
extern M2C_UNK func_02045a3c;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112834(void) {
    func_02112044(&data_02139294, 2, 0x34, &func_02045a3c, &func_020459d0);
    func_02111e88(0, &func_02010950, &data_02139288);
    func_02112044(&data_027e0014, 2, 0x34, &func_02045a3c, &func_020459d0);
    func_02111e88(0, &func_0201092c, &data_027e0008);
}
