/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_02111d4c(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_02111f08(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK data_02139148;
extern M2C_UNK data_02139154;
extern M2C_UNK data_027e0008;
extern M2C_UNK data_027e0014;
extern M2C_UNK func_0201092c;
extern M2C_UNK func_02010950;
extern M2C_UNK func_02045958;
extern M2C_UNK func_020459c4;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021126f8(void) {
    func_02111f08(&data_02139154, 2, 0x34, &func_020459c4, &func_02045958);
    func_02111d4c(0, &func_02010950, &data_02139148);
    func_02111f08(&data_027e0014, 2, 0x34, &func_020459c4, &func_02045958);
    func_02111d4c(0, &func_0201092c, &data_027e0008);
}
