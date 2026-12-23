/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 data_02128960[][64];
void func_020ea8c4(u8 *dst, s32 pitch, s16 *in, s32 *q);

void lbl_020ea518(u8 *dst, s32 pitch, s16 *in, s32 q) {
    func_020ea8c4(dst, pitch, in, data_02128960[q]);
}
