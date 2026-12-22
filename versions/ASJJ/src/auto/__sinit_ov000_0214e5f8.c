/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK data_ov000_0214e6ac;
extern M2C_UNK data_ov000_0214e6c0;
extern M2C_UNK data_ov000_0214e6f8;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov000_0214e5f8(void) {
    M2C_FIELD(&data_ov000_0214e6c0, s32 *, 4)    = 0;
    M2C_FIELD(&data_ov000_0214e6c0, s32 *, 0xC)  = 0x999;
    M2C_FIELD(&data_ov000_0214e6c0, s32 *, 0x14) = 0x1000;
    M2C_FIELD(&data_ov000_0214e6f8, s32 *, 0x1C) = 0x1300;
    M2C_FIELD(&data_ov000_0214e6f8, s32 *, 0x3C) = 0x18C0;
    M2C_FIELD(&data_ov000_0214e6f8, s32 *, 0x5C) = 0x1580;
    M2C_FIELD(&data_ov000_0214e6f8, s32 *, 0x7C) = 0x1E80;
    M2C_FIELD(&data_ov000_0214e6f8, s32 *, 0x9C) = 0xBC0;
    M2C_FIELD(&data_ov000_0214e6ac, s32 *, 4)    = 0;
    M2C_FIELD(&data_ov000_0214e6ac, s32 *, 0xC)  = 0x1000;
}
