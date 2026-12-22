/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_0205134c(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
s32 func_0205161c(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_02051b54(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
s32 func_020524a8(s32);                             /* extern */
extern u8 data_0213df5c;

void func_ov014_02149fcc(void *unused0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    u8 *p = *(u8 **) &data_0213df5c;

    temp_r4 = *(s32 *) (p + 0x70);
    func_02051b54(4, 0, 0);
    temp_r5 = func_0205134c(arg1, 0x4B, 0x28, func_020524a8(temp_r4 + 0x7CA), 0);
    func_02051b54(3, 0, 0);
    temp_r5_2 = func_0205161c(temp_r5, 0x14, 0x5B, 0xD7, func_020524a8(temp_r4 + 0x7CE), 0);
    func_0205161c(temp_r5_2, 0x14, 0x89, 0xD7, func_020524a8(temp_r4 + 0x7D2), 0);
}
