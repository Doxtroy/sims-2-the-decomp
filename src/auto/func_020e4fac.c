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

void func_020e4fac(s32 *a, s32 *w) {
    s32 wn4r, x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i;
    s32 y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i;
    s32 y4r, y4i, y5r, y5i, y6r, y6i, y7r, y7i;

    wn4r  = w[1];
    x0r   = a[0] + a[8];
    x0i   = a[1] + a[9];
    x1r   = a[0] - a[8];
    x1i   = a[1] - a[9];
    x2r   = a[4] + a[12];
    x2i   = a[5] + a[13];
    x3r   = a[4] - a[12];
    x3i   = a[5] - a[13];
    y0r   = x0r + x2r;
    y0i   = x0i + x2i;
    y2r   = x0r - x2r;
    y2i   = x0i - x2i;
    y1r   = x1r - x3i;
    y1i   = x1i + x3r;
    y3r   = x1r + x3i;
    y3i   = x1i - x3r;
    x0r   = a[2] + a[10];
    x0i   = a[3] + a[11];
    x1r   = a[2] - a[10];
    x1i   = a[3] - a[11];
    x2r   = a[6] + a[14];
    x2i   = a[7] + a[15];
    x3r   = a[6] - a[14];
    x3i   = a[7] - a[15];
    y4r   = x0r + x2r;
    y4i   = x0i + x2i;
    y6r   = x0r - x2r;
    y6i   = x0i - x2i;
    x0r   = x1r - x3i;
    x0i   = x1i + x3r;
    x2r   = x1r + x3i;
    x2i   = x1i - x3r;
    y5r   = MulQ24(wn4r, x0r - x0i);
    y5i   = MulQ24(wn4r, x0r + x0i);
    y7r   = MulQ24(wn4r, x2r - x2i);
    y7i   = MulQ24(wn4r, x2r + x2i);
    a[8]  = y1r + y5r;
    a[9]  = y1i + y5i;
    a[10] = y1r - y5r;
    a[11] = y1i - y5i;
    a[12] = y3r - y7i;
    a[13] = y3i + y7r;
    a[14] = y3r + y7i;
    a[15] = y3i - y7r;
    a[0]  = y0r + y4r;
    a[1]  = y0i + y4i;
    a[2]  = y0r - y4r;
    a[3]  = y0i - y4i;
    a[4]  = y2r - y6i;
    a[5]  = y2i + y6r;
    a[6]  = y2r + y6i;
    a[7]  = y2i - y6r;
}
