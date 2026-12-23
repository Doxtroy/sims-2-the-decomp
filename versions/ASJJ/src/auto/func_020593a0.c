/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_0200fb30(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_020105d0(s32);                         /* extern */
M2C_UNK func_02011090(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_0203c574();                            /* extern */
M2C_UNK func_0204eefc();                            /* extern */
M2C_UNK func_020d54a8(M2C_UNK);                     /* extern */
extern void *data_0213df5c;
extern void *data_0213e0a8;
extern s32 data_027e0000;
extern M2C_UNK data_027e0014;

void func_020593a0(void) {
    func_020105d0((data_027e0000 * 0x34) + (s32) &data_027e0014);
    func_0204eefc();
    M2C_FIELD(data_0213df5c, s8 *, 0x303c) = 0;
    func_020d54a8(0xE6);
    func_0203c574();
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_02011090(M2C_FIELD(data_0213e0a8, s32 *, 0xF8), 0xC7, 0, 1, 0);
    func_0200fb30(M2C_FIELD(data_0213e0a8, s32 *, 0xF8), 0, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
        return;
    }
    data_027e0000 = 0;
}
