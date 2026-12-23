/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *font[2];
    u8 pad8[0x3C];
} FontSet;

extern FontSet data_0213d6a0[];
extern s32 data_027e0000;

/* Line height of a text in the current font set: the larger of its two fonts, 0 for an empty text. */
u8 func_02051958(u8 *arg0) {
    u8 r = 0;
    if (*arg0 != 0) {
        u8 a = data_0213d6a0[data_027e0000].font[0][8];
        u8 b = data_0213d6a0[data_027e0000].font[1][8];
        r    = b > a ? b : a;
    }
    return r;
}
