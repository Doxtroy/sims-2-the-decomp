/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 cell[0x20][0x30];
    s32 color;
} G;

s32 func_020f5eb8(s32, s32);

static inline s32 Abs(s32 x) {
    return x < 0 ? -x : x;
}

void func_020b3cbc(G *g, s32 x, s32 y, s32 x1, s32 y1) {
    s32 sx;
    s32 dy;
    s32 n;
    s32 dx;
    s32 sy;
    s32 fx;
    s32 fy;
    s32 i;

    dx = (s16) (x1 - x);
    dy = (s16) (y1 - y);
    n  = Abs(dx);
    if (Abs(dy) > n) {
        n = Abs(dy);
    }
    if (n <= 0) {
        return;
    }
    sx = func_020f5eb8(dx << 12, n << 12);
    sy = func_020f5eb8(dy << 12, n << 12);
    fx = x << 12;
    fy = y << 12;
    for (i = 0; i <= n; i++) {
        g->cell[y][x] = g->color;
        fx += sx;
        fy += sy;
        y = (fy + 0x800) >> 12;
        x = (fx + 0x800) >> 12;
    }
}
