/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *font[2];
    u8 pad8[0x3C];
} FontSet;

s32 func_02050bf4(s32, s32, s32, u8 *);
s32 func_020519a8(u8 *);
extern FontSet data_0213d6a0[];
extern s32 data_027e0000;

static inline u8 LineHeight(u8 *text) {
    u8 r = 0;
    if (*text != 0) {
        u8 a = data_0213d6a0[data_027e0000].font[0][8];
        u8 b = data_0213d6a0[data_027e0000].font[1][8];
        r    = b > a ? b : a;
    }
    return r;
}

s32 func_0205134c(s32 arg0, s32 arg1, s32 arg2, u8 *arg3, s32 arg4) {
    if (arg4 == 1) {
        arg1 -= (func_020519a8(arg3) + 1) / 2;
    } else if (arg4 == 2) {
        arg1 -= func_020519a8(arg3);
    }
    if (arg4 == 4) {
        arg2 -= (LineHeight(arg3) + 1) / 2;
    } else if (arg4 == 8) {
        arg2 -= LineHeight(arg3);
    }
    return func_02050bf4(arg0, arg1, arg2, arg3);
}
