/* compiler: 1.2/b56 -nointerworking -pragma "opt_addtogetherconstantpartsoftreeexpressions off" */
#include "m2c.h"

/* 8.24 fixed point multiply */
static inline s32 MulQ24(s32 a, s32 b) {
    s32 hi, lo;

    asm {
        smull lo, hi, a, b
        mov hi, hi, lsl #8
        orr hi, hi, lo, lsr #24
    }
    return hi;
}

void func_020e4cb8(s32 *a, s32 *w) {
    s32 wn4r, wk1r, wk1i, x0r, x0i, x1r, x1i;
    s32 y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i;
    s32 y4r, y4i, y5r, y5i, y6r, y6i, y7r, y7i;

    wn4r  = w[1];
    wk1r  = w[4];
    wk1i  = w[5];
    y0r   = a[0] - a[9];
    y0i   = a[1] + a[8];
    y1r   = a[0] + a[9];
    y1i   = a[1] - a[8];
    x0r   = a[4] - a[13];
    x0i   = a[5] + a[12];
    y2r   = MulQ24(wn4r, x0r - x0i);
    y2i   = MulQ24(wn4r, x0i + x0r);
    x0r   = a[4] + a[13];
    x0i   = a[5] - a[12];
    y3r   = MulQ24(wn4r, x0r - x0i);
    y3i   = MulQ24(wn4r, x0i + x0r);
    x0r   = a[2] - a[11];
    x0i   = a[3] + a[10];
    y4r   = MulQ24(wk1r, x0r) - MulQ24(wk1i, x0i);
    y4i   = MulQ24(wk1r, x0i) + MulQ24(wk1i, x0r);
    x0r   = a[2] + a[11];
    x0i   = a[3] - a[10];
    y5r   = MulQ24(wk1i, x0r) - MulQ24(wk1r, x0i);
    y5i   = MulQ24(wk1i, x0i) + MulQ24(wk1r, x0r);
    x0r   = a[6] - a[15];
    x0i   = a[7] + a[14];
    y6r   = MulQ24(wk1i, x0r) - MulQ24(wk1r, x0i);
    y6i   = MulQ24(wk1i, x0i) + MulQ24(wk1r, x0r);
    x0r   = a[6] + a[15];
    x0i   = a[7] - a[14];
    y7r   = MulQ24(wk1r, x0r) - MulQ24(wk1i, x0i);
    y7i   = MulQ24(wk1r, x0i) + MulQ24(wk1i, x0r);
    x0r   = y0r + y2r;
    x0i   = y0i + y2i;
    x1r   = y4r + y6r;
    x1i   = y4i + y6i;
    a[0]  = x0r + x1r;
    a[1]  = x0i + x1i;
    a[2]  = x0r - x1r;
    a[3]  = x0i - x1i;
    x0r   = y0r - y2r;
    x0i   = y0i - y2i;
    x1r   = y4r - y6r;
    x1i   = y4i - y6i;
    a[4]  = x0r - x1i;
    a[5]  = x0i + x1r;
    a[6]  = x0r + x1i;
    a[7]  = x0i - x1r;
    x0r   = y1r - y3i;
    x0i   = y1i + y3r;
    x1r   = y5r - y7r;
    x1i   = y5i - y7i;
    a[8]  = x0r + x1r;
    a[9]  = x0i + x1i;
    a[10] = x0r - x1r;
    a[11] = x0i - x1i;
    x0r   = y1r + y3i;
    x0i   = y1i - y3r;
    x1r   = y5r + y7r;
    x1i   = y5i + y7i;
    a[12] = x0r - x1i;
    a[13] = x0i + x1r;
    a[14] = x0r + x1i;
    a[15] = x0i - x1r;
}
