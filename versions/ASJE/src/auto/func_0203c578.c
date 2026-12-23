/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 *map;
    u8 pad_04[0x70];
} BgLayer;

typedef struct {
    BgLayer bg[4];
    u8 pad_1d0[8];
} BgEngine;

extern s32 data_027e0000;
extern BgEngine data_0213930c[];

/* Draws a w x h window frame with 9 consecutive tiles (corners, edges, fill) on a 32-tile-wide BG map. */
void func_0203c578(s32 layer, u16 tile, s32 pal, s32 x, s32 y, u32 w, u32 h) {
    u32 j;
    u16 *p;
    u32 i;
    u16 v;
    u32 k;
    u32 n;

    p = data_0213930c[data_027e0000].bg[layer].map;
    p += y * 32;
    *(u16 *) ((u8 *) p + x * 2) = tile | (pal << 12);
    v                           = tile | (pal << 12);
    p += x;
    for (i = 0; i < w - 2; i++) {
        p[i + 1] = v + 1;
    }
    n        = w - 2;
    p[n + 1] = v + 2;
    p += 32;
    for (j = 0; j < h - 2; j++) {
        p[0] = v + 3;
        for (k = 0; k < w - 2; k++) {
            p[k + 1] = v + 4;
        }
        *(u16 *) ((n << 1) + (u32) p + 2) = v + 5;
        p += 32;
    }
    p[0] = v + 6;
    for (i = 0; i < w - 2; i++) {
        p[i + 1] = v + 7;
    }
    n        = w - 2;
    p[n + 1] = v + 8;
}
