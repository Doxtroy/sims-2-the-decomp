/* compiler: 1.2/b56 */
#include "m2c.h"

static inline u16 BlendW(u32 a, u32 b, u32 wa, u32 wb, u32 sh) {
    return (u16) (((((a & 0x7c1f) * wa + (b & 0x7c1f) * wb) >> sh) & 0x7c1f) |
                  ((((a & 0x3e0) * wa + (b & 0x3e0) * wb) >> sh) & 0x3e0));
}

u16 func_020f2c1c(u16 *pal, u32 idx, u32 c) {
    u32 n;
    u32 i;
    u32 j;
    u32 a;
    u32 b;

    if (idx & 0x20000000) {
        return (u16) idx;
    }
    pal = (u16 *) ((u8 *) pal + (idx & 0xffff));
    if ((idx & 0xc0000000) == 0) {
        return pal[c];
    }
    n = (idx & 0x1fff0000) >> 16;
    if (idx & 0x40000000) {
        if (c & 1) {
            if (c > n) {
                j = n >> 1;
                return pal[j + 1];
            }
            i = c >> 1;
        } else {
            i = c >> 1;
            return pal[i];
        }
    } else {
        if (c & 3) {
            if (c > n) {
                n >>= 2;
                return (pal + n)[c & 3];
            }
            if (c & 1) {
                if (c & 2) {
                    j = c >> 2;
                    i = j + 1;
                } else {
                    i = c >> 2;
                    j = i + 1;
                }
                a = pal[i];
                b = pal[j];
                return BlendW(a, b, 3, 1, 2);
            }
            i = c >> 2;
        } else {
            i = c >> 2;
            return pal[i];
        }
    }
    a = pal[i];
    b = pal[i + 1];
    return BlendW(a, b, 1, 1, 1);
}
