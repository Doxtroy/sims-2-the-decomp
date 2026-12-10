/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 p0[0x44];
    u8 *f44;
    u8 b48[0x650 - 0x48];
    u8 b650[0x20][0x30];
    s32 fc50;
    u8 fc54, fc55, fc56;
    u8 p4;
    s32 fc58, fc5c, fc60, fc64;
    u8 fc68;
} A;
typedef struct {
    u8 b[0x600];
    s32 f600;
} G;
typedef struct {
    G *p;
} GG;

extern GG data_0213e5a0;
s32 func_020f5d18(s32, s32);

static inline s32 Abs(s32 x) {
    return x < 0 ? -x : x;
}

void func_0209cf74(A *a, s32 mode, s32 flag) {
    s32 row = (a->fc5c - 8) >> 2;
    s32 col = (a->fc58 - 0x20) >> 2;
    s32 pr  = a->fc60;
    s32 pc  = a->fc64;
    s32 dx;
    s32 dy;
    s32 n;
    s32 i;
    if (a->fc68 == 0) {
        return;
    }
    if (flag != 0) {
        pc = col;
        pr = row;
    }
    dx = pc - col;
    dy = pr - row;
    n  = Abs(dx);
    if (Abs(dy) > n) {
        n = Abs(dy);
    }
    if (n > 0) {
        s32 sx;
        s32 sy;
        s32 cx;
        s32 cy;
        s32 v;
        u8 *src;
        s32 j;
        s32 k;
        s32 fx;
        s32 fy;
        sx = func_020f5d18(dx << 12, n);
        sy = func_020f5d18(dy << 12, n);
        fx = col << 12;
        fy = row << 12;
        for (i = 0; i <= n; i++) {
            cy = (fy + 0x800) >> 12;
            cx = (fx + 0x800) >> 12;
            if (mode != 0) {
                v = 1;
            } else {
                v = data_0213e5a0.p->f600;
            }
            src = a->f44;
            for (j = cy - 1; j <= cy + 1; j++) {
                if (j < 0 || j >= 0x20) {
                    src += 3;
                } else {
                    for (k = cx - 1; k <= cx + 1; k++) {
                        if (*src != 0 && k >= 0 && k < 0x30) {
                            a->b650[j][k] = v;
                        }
                        src++;
                    }
                }
            }
            fx += sx;
            fy += sy;
        }
    } else {
        s32 v;
        u8 *src;
        s32 j;
        s32 k;
        src = a->f44;
        if (mode != 0) {
            v = 1;
        } else {
            v = data_0213e5a0.p->f600;
        }
        for (j = row - 1; j <= row + 1; j++) {
            if (j < 0 || j >= 0x20) {
                src += 3;
            } else {
                for (k = col - 1; k <= col + 1; k++) {
                    if (*src != 0 && k >= 0 && k < 0x30) {
                        a->b650[j][k] = v;
                    }
                    src++;
                }
            }
        }
    }
    a->fc60 = row;
    a->fc64 = col;
}
