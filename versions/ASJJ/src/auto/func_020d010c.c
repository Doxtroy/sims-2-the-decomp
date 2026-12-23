/* compiler: 1.2/sp2p3 -thumb -pragma "opt_arithtransformation off" */
#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u64 vu64;
typedef volatile s32 vs32;

typedef struct Cfg {
    u8 pad[0x2f];
    u8 flags;
} Cfg;

extern Cfg *data_02141ff4;
extern s32 *data_02136694;
extern s32 *data_02136690;
extern u16 data_02127ce8[];
extern u16 data_021276a8[];

s32 func_020d010c(s32 a, s32 b) {
    s64 d;

    if (b == 0) {
        return a;
    }
    if (data_02141ff4->flags & 8) {
        if (b > 0) {
            if (b > 0x3ff) {
                b = 0x3ff;
            }
            a = a / 64;
            a = a * (data_02136694[b >> 2] / 64) / 16 / 64;
            a = a * (data_02136690[b & 3] / 64) / 16;
        } else if (b < 0) {
            b = -b;
            if (b > 0x3ff) {
                b = 0x3ff;
            }
            a = a / 64;
            a = a * (s32) ((u32) data_02127ce8[b >> 2] >> 6) / 16 / 64;
            a = a * (s32) ((u32) data_021276a8[b & 3] >> 6) / 16;
        }
        return a;
    }
    d = 0xda7600 - (s64) b * (u32) a;
    if (d <= 0) {
        return 0x3fff800;
    }
    *(vu16 *) 0x04000280 = 2;
    *(vu64 *) 0x04000290 = (u32) a * 0xda7600LL;
    *(vu64 *) 0x04000298 = d;
    while (*(vu16 *) 0x04000280 & 0x8000) {
    }
    return *(vs32 *) 0x040002a0;
}
