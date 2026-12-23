/* compiler: 1.2/sp2p3  */
#include "m2c.h"

u32 func_0200e938(s32);                             /* extern */
u32 func_0200e944(s32);                             /* extern */
M2C_UNK func_0200e950(s32, u16, M2C_UNK);           /* extern */
M2C_UNK func_02011090(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
s32 func_0202d334(void *, M2C_UNK);                 /* extern */
M2C_UNK func_0204811c(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_020834b8(void *, M2C_UNK);             /* extern */
extern s32 data_02139a84;
extern void *data_0213df5c;
extern void *data_0213e0a8;

s32 func_0202d814(void *arg0, s32 arg1, M2C_UNK arg2) {
    u16 temp_r1;
    u32 var_r4;

    switch (arg1) {                                 /* irregular */
        case 10:
            return func_0202d334(arg0, arg2);
        case 32:
            func_02011090(M2C_FIELD(arg0, void **, 4), arg2, 0, 1, 0);
            return 0;
        case 50:
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 0xA) == 0xB3) {
                func_020834b8(data_0213df5c + 0x18, arg2);
                func_0204811c(data_02139a84, 9, 0, 0, 0, 0);
                func_0204811c(data_02139a84, 0xA, 1, 5, M2C_FIELD(data_0213e0a8, s32 *, 0xF4), 0);
            } else {
                var_r4 = func_0200e944(M2C_FIELD(data_0213e0a8, s32 *, 0xF8));
                if (func_0200e938(M2C_FIELD(data_0213e0a8, s32 *, 0xF8)) <= 3U) {
                    var_r4 = func_0200e938(M2C_FIELD(data_0213e0a8, s32 *, 0xF8));
                }
                if (var_r4 < 3U) {
                    temp_r1                                 = var_r4 + 1;
                    M2C_FIELD(data_0213df5c, u16 *, 0x47c8) = temp_r1;
                    func_0200e950(M2C_FIELD(data_0213e0a8, s32 *, 0xF8), temp_r1, 1);
                }
                M2C_FIELD(data_0213df5c, s32 *, 0x47cc) = (s32) M2C_FIELD(data_0213df5c, s32 *, 0x4814);
            }
            return 0;
        default:
            return 0;
    }
}
