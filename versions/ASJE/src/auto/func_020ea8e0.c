/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 data_02128d20[][64];
void func_020ea900(u8 *dst, s32 pitch, s16 *in, s32 *q);

void func_020ea8e0(u8 *dst, s32 pitch, s16 *in, s32 q) {
    func_020ea900(dst, pitch, in, data_02128d20[q]);
}
