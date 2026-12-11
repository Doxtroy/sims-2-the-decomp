/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void (*data_0213e55c)(s32);
extern u8 data_027e0000;
extern u32 *data_027e10fc;
extern u32 *data_027e1100;

void func_01ffb8d0(void) {
    s32 v = *(volatile u16 *) 0x4000006;
    u32 *dst;
    u32 *src;
    s32 i;

    if (v > 0xBF) {
        *(u32 *) ((u32) &data_027e0000 + 0x3FF8) |= 2;
        return;
    }
    i      = (v + 1) * 4;
    src    = &data_027e10fc[i];
    dst    = data_027e1100;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    if (data_0213e55c != 0) {
        data_0213e55c(v);
    }
    *(u32 *) ((u32) &data_027e0000 + 0x3FF8) |= 2;
}
