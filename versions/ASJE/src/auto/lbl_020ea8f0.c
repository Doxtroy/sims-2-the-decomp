/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 data_02128d20[][64];
void func_020eac9c(u8 *dst, s32 pitch, s16 *in, s32 *q);

void lbl_020ea8f0(u8 *dst, s32 pitch, s16 *in, s32 q) {
    func_020eac9c(dst, pitch, in, data_02128d20[q]);
}
