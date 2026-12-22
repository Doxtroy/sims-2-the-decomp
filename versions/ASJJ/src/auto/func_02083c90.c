/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void func_0207d0a4(M2C_UNK, M2C_UNK);

extern s32 data_0213df5c;

void func_02083c90(s32 arg0, s32 arg1) {
    s32 temp_ip;

    temp_ip                                        = M2C_FIELD(arg0, s32 *, 0x214c);
    M2C_FIELD(arg0, s32 *, 0x214c)                 = (s32) (temp_ip + 1);
    M2C_FIELD((arg0 + (temp_ip * 2)), s16 *, 0x10) = (s16) arg1;
    func_0207d0a4(data_0213df5c + 0x21e4, arg1);
    M2C_FIELD(arg0, s8 *, 0x2149) = 1;
}
