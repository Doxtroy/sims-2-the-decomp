/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK data_021392f8;
extern M2C_UNK data_02139314;
extern s32 data_027e0000;

typedef struct {
    s32 v;
} Fx;

void func_0203c0d4(s32 arg0, s32 arg1) {
    Fx a0;
    Fx a1;
    Fx b0;
    Fx b1;
    s32 v;
    s32 f;
    s32 o;
    u8 *p;

    v                   = arg1 << 16;
    o                   = arg0 * 0x74;
    f                   = data_027e0000 * 0x1D8;
    p                   = (u8 *) &data_021392f8 + f + o;
    a0.v                = v;
    b0                  = a0;
    *(s32 *) (p + 0x2C) = b0.v;
    a1.v                = v;
    b1                  = a1;
    *(s32 *) (p + 0x24) = b1.v;
    *(u32 *) ((u8 *) &data_02139314 + f + o) |= 0x500;
}
