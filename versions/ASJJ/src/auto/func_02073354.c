/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern void *data_0213df5c;

void func_02073354(void *arg0) {
    s32 temp_ip;

    temp_ip = M2C_FIELD(data_0213df5c, s32 *, 0x4814);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2CC) <= temp_ip) {
        M2C_FIELD(arg0, s32 *, 0x2CC) = (s32) (temp_ip + ((M2C_FIELD(data_0213df5c, u8 *, 0x67) * 0x1C20) + 0x3F480));
    }
    M2C_FIELD(data_0213df5c, s32 *, 0) = (s32) (M2C_FIELD(data_0213df5c, s32 *, 0) | 0x10);
}
