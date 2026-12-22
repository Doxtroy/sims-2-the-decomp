/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_020462e0(void *, u32, s32);            /* extern */
M2C_UNK func_0204811c(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern s32 data_02139a84;
extern void *data_0213df5c;

void func_020ccb3c(void *arg0) {
    s32 var_r4;
    u32 temp_r1;
    u32 temp_r2;
    void *temp_r2_2;
    void *temp_r3;

    temp_r3 = M2C_FIELD(data_0213df5c, void **, 0x47a4);
    if (M2C_FIELD(temp_r3, s32 *, 0x228) == 0xB) {
        func_0204811c(data_02139a84, 0x2E, 0, 0, 0, 0);
        func_0204811c(data_02139a84, 0x30, 1, 8, 0, 0);
        return;
    }
    temp_r2 = M2C_FIELD(arg0, u32 *, 0xB8);
    temp_r1 = M2C_FIELD(arg0, u32 *, 0xB4);
    if (temp_r1 >= temp_r2) {
        M2C_FIELD(temp_r3, s32 *, 0x428) = 0xB;
        return;
    }
    if ((u32) (temp_r1 + 0x10) <= temp_r2) {
        var_r4 = 0x10;
    } else {
        var_r4 = temp_r2 - temp_r1;
        if (var_r4 < 0) {
            var_r4 = 0;
        }
    }
    if (var_r4 > 0) {
        func_020462e0(temp_r3 + 0x45b, temp_r1, var_r4);
    }
    temp_r2_2                                                         = M2C_FIELD(data_0213df5c, void **, 0x47a4);
    M2C_FIELD(temp_r2_2, u8 *, 0x459)                                 = (u8) (M2C_FIELD(temp_r2_2, u8 *, 0x459) + 1);
    M2C_FIELD(M2C_FIELD(data_0213df5c, void **, 0x47a4), s8 *, 0x45a) = (s8) var_r4;
    M2C_FIELD(arg0, u32 *, 0xB4)                                      = (u32) (M2C_FIELD(arg0, u32 *, 0xB4) + var_r4);
}
