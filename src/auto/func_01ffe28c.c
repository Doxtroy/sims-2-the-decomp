/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct HTbl {
    u32 aff[768];
    u16 win[264];
} HTbl;

typedef struct Oam {
    u16 a0;
    u16 a1;
    u16 a2;
    u16 a3;
} Oam;

extern void (*data_0213e55c)(s32);
extern u8 data_027e0000;
extern HTbl data_027e00fc;
extern u32 *data_027e20cc;
extern u16 *data_027e20d0;
extern s32 data_027e20d4;

void func_01ffe28c(void) {
    s32 v = *(volatile u16 *) 0x4000006;
    u32 *dst;
    u32 *src;
    u16 *w;
    s32 i;
    s32 j;

    if (v == 0x106) {
        dst    = data_027e20cc;
        dst[0] = data_027e00fc.aff[0];
        dst[1] = data_027e00fc.aff[1];
        dst[2] = data_027e00fc.aff[2];
        dst[3] = data_027e00fc.aff[3];
    }
    if (v > 0xBF) {
        *(u32 *) ((u32) &data_027e0000 + 0x3FF8) |= 2;
        return;
    }
    if (v == 0 && data_027e20d0 != 0) {
        data_027e20d4 = (s32) (((Oam *) 0x7000400)[*data_027e20d0 & 0xFF].a1 << 23) >> 23;
    }
    i      = (v + 1) * 4;
    src    = &data_027e00fc.aff[i];
    dst    = data_027e20cc;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    if (v > 0x22 && v < 0x7B) {
        j                  = (v - 0x23) * 3;
        w                  = &((HTbl *) (u32) &data_027e00fc)->win[j];
        *(u16 *) 0x50005E0 = w[0];
        *(u16 *) 0x4001052 = w[1];
        if (data_027e20d0 != 0) {
            ((Oam *) 0x7000400)[*data_027e20d0 & 0xFF].a1 =
                (((Oam *) 0x7000400)[*data_027e20d0 & 0xFF].a1 & 0xFE00) | ((data_027e20d4 + (s16) w[2]) & 0x1FF);
        }
    }
    if (data_0213e55c != 0) {
        data_0213e55c(v);
    }
    *(u32 *) ((u32) &data_027e0000 + 0x3FF8) |= 2;
}
