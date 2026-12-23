/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 func_02046880(M2C_UNK);                         /* extern */
M2C_UNK func_020c3e54();                            /* extern */
s32 func_020c3ef0();                                /* extern */
M2C_UNK func_020c40c8(s32);                         /* extern */
M2C_UNK func_020c7f84();                            /* extern */
extern s8 data_0213d270;
extern void *data_0213df5c;
extern M2C_UNK data_0213fd20;
extern s8 data_02141fe0;
extern s8 data_02141fe4;
extern s16 data_02141fec;
extern s32 data_02141ff0;

void func_020cb2a0(void *arg0) {
    s32 var_r0;

    if (M2C_FIELD(data_0213df5c, s32 *, 0x47a4) == 0) {
        var_r0 = func_02046880(0x498);
        if (var_r0 != 0) {
            var_r0 = func_020c3ef0();
        }
        M2C_FIELD(data_0213df5c, s32 *, 0x47a4) = var_r0;
        data_0213d270                           = 0;
        M2C_FIELD(&data_0213fd20, s32 *, 8)     = 0x107;
        func_020c40c8(0x2710);
        func_020c7f84();
        M2C_FIELD(&data_0213fd20, s32 *, 8) = 0x107;
        M2C_FIELD(arg0, s8 *, 0x30)         = 1;
    }
    if (M2C_FIELD(data_0213df5c, s32 *, 0x47a4) != 0) {
        func_020c3e54();
    }
    data_02141fe4                = 0;
    data_02141ff0                = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    data_02141fe0                = 0;
    data_02141fec                = 0;
}
