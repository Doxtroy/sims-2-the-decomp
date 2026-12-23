/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 data_02128960[][64];
void func_020ea528(u8 *dst, s32 pitch, s16 *in, s32 *q);

void func_020ea508(u8 *dst, s32 pitch, s16 *in, s32 q) {
    func_020ea528(dst, pitch, in, data_02128960[q]);
}
