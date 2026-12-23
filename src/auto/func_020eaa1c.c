/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 data_02128e60[][64];
void func_020eaa3c(u8 *dst, s32 pitch, s16 *in, s32 *q);

void func_020eaa1c(u8 *dst, s32 pitch, s16 *in, s32 q) {
    func_020eaa3c(dst, pitch, in, data_02128e60[q]);
}
