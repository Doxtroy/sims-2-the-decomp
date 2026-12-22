/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK func_02046ae0(void *, M2C_UNK);
M2C_UNK func_02046b38(void *, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK func_02089cac(void *);
extern M2C_UNK data_02131498;
extern M2C_UNK data_02134a8c;
extern M2C_UNK data_02134aac;
void *func_020ad714(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    func_02046b38(arg0, 0x13, arg1, arg2, arg3);
    M2C_FIELD(arg0, M2C_UNK **, 0x24) = &data_02131498;
    M2C_FIELD(arg0, M2C_UNK **, 0)    = &data_02134a8c;
    M2C_FIELD(arg0, M2C_UNK **, 0x24) = &data_02134aac;
    M2C_FIELD(arg0, u8 *, 0x28)       = 0xFF;
    func_02089cac((u8 *) arg0 + 0x2C);
    func_02046ae0((u8 *) arg0 + 0x104, 0x20);
    M2C_FIELD(arg0, s32 *, 0x10c) = 0;
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    M2C_FIELD(arg0, s32 *, 0x114) = arg2;
    return arg0;
}
