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

void func_020e60fc(s32 n, s32 *a, s32 *w) {
    s32 j, j0, j1, j2, j3, k, kr, m, mh;
    s32 wn4r, wk1r, wk1i, wk3r, wk3i, wd1r, wd1i, wd3r, wd3i;
    s32 x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i, y0r, y0i, y2r, y2i;

    mh        = n >> 3;
    m         = 2 * mh;
    wn4r      = w[1];
    j1        = m;
    j2        = j1 + m;
    j3        = j2 + m;
    x0r       = a[0] - a[j2 + 1];
    x0i       = a[1] + a[j2];
    x1r       = a[0] + a[j2 + 1];
    x1i       = a[1] - a[j2];
    x2r       = a[j1] - a[j3 + 1];
    x2i       = a[j1 + 1] + a[j3];
    x3r       = a[j1] + a[j3 + 1];
    x3i       = a[j1 + 1] - a[j3];
    y0r       = MulQ24(wn4r, x2r - x2i);
    y0i       = MulQ24(wn4r, x2i + x2r);
    a[0]      = x0r + y0r;
    a[1]      = x0i + y0i;
    a[j1]     = x0r - y0r;
    a[j1 + 1] = x0i - y0i;
    y0r       = MulQ24(wn4r, x3r - x3i);
    y0i       = MulQ24(wn4r, x3i + x3r);
    a[j2]     = x1r - y0i;
    a[j2 + 1] = x1i + y0r;
    a[j3]     = x1r + y0i;
    a[j3 + 1] = x1i - y0r;
    k         = 0;
    kr        = 2 * m;
    for (j = 2; j < mh; j += 2) {
        k += 4;
        wk1r = w[k];
        wk1i = w[k + 1];
        wk3r = w[k + 2];
        wk3i = -w[k + 3];
        kr -= 4;
        wd1i      = w[kr];
        wd1r      = w[kr + 1];
        wd3i      = w[kr + 2];
        wd3r      = -w[kr + 3];
        j1        = j + m;
        j2        = j1 + m;
        j3        = j2 + m;
        x0r       = a[j] - a[j2 + 1];
        x0i       = a[j + 1] + a[j2];
        x1r       = a[j] + a[j2 + 1];
        x1i       = a[j + 1] - a[j2];
        x2r       = a[j1] - a[j3 + 1];
        x2i       = a[j1 + 1] + a[j3];
        x3r       = a[j1] + a[j3 + 1];
        x3i       = a[j1 + 1] - a[j3];
        y0r       = MulQ24(wk1r, x0r) - MulQ24(wk1i, x0i);
        y0i       = MulQ24(wk1r, x0i) + MulQ24(wk1i, x0r);
        y2r       = MulQ24(wd1r, x2r) - MulQ24(wd1i, x2i);
        y2i       = MulQ24(wd1r, x2i) + MulQ24(wd1i, x2r);
        a[j]      = y0r + y2r;
        a[j + 1]  = y0i + y2i;
        a[j1]     = y0r - y2r;
        a[j1 + 1] = y0i - y2i;
        y0r       = MulQ24(wk3r, x1r) + MulQ24(wk3i, x1i);
        y0i       = MulQ24(wk3r, x1i) - MulQ24(wk3i, x1r);
        y2r       = MulQ24(wd3r, x3r) + MulQ24(wd3i, x3i);
        y2i       = MulQ24(wd3r, x3i) - MulQ24(wd3i, x3r);
        a[j2]     = y0r + y2r;
        a[j2 + 1] = y0i + y2i;
        a[j3]     = y0r - y2r;
        a[j3 + 1] = y0i - y2i;
        j0        = m - j;
        j1        = j0 + m;
        j2        = j1 + m;
        j3        = j2 + m;
        x0r       = a[j0] - a[j2 + 1];
        x0i       = a[j0 + 1] + a[j2];
        x1r       = a[j0] + a[j2 + 1];
        x1i       = a[j0 + 1] - a[j2];
        x2r       = a[j1] - a[j3 + 1];
        x2i       = a[j1 + 1] + a[j3];
        x3r       = a[j1] + a[j3 + 1];
        x3i       = a[j1 + 1] - a[j3];
        y0r       = MulQ24(wd1i, x0r) - MulQ24(wd1r, x0i);
        y0i       = MulQ24(wd1i, x0i) + MulQ24(wd1r, x0r);
        y2r       = MulQ24(wk1i, x2r) - MulQ24(wk1r, x2i);
        y2i       = MulQ24(wk1i, x2i) + MulQ24(wk1r, x2r);
        a[j0]     = y0r + y2r;
        a[j0 + 1] = y0i + y2i;
        a[j1]     = y0r - y2r;
        a[j1 + 1] = y0i - y2i;
        y0r       = MulQ24(wd3i, x1r) + MulQ24(wd3r, x1i);
        y0i       = MulQ24(wd3i, x1i) - MulQ24(wd3r, x1r);
        y2r       = MulQ24(wk3i, x3r) + MulQ24(wk3r, x3i);
        y2i       = MulQ24(wk3i, x3i) - MulQ24(wk3r, x3r);
        a[j2]     = y0r + y2r;
        a[j2 + 1] = y0i + y2i;
        a[j3]     = y0r - y2r;
        a[j3 + 1] = y0i - y2i;
    }
    wk1r      = w[m];
    wk1i      = w[m + 1];
    j0        = mh;
    j1        = j0 + m;
    j2        = j1 + m;
    j3        = j2 + m;
    x0r       = a[j0] - a[j2 + 1];
    x0i       = a[j0 + 1] + a[j2];
    x1r       = a[j0] + a[j2 + 1];
    x1i       = a[j0 + 1] - a[j2];
    x2r       = a[j1] - a[j3 + 1];
    x2i       = a[j1 + 1] + a[j3];
    x3r       = a[j1] + a[j3 + 1];
    x3i       = a[j1 + 1] - a[j3];
    y0r       = MulQ24(wk1r, x0r) - MulQ24(wk1i, x0i);
    y0i       = MulQ24(wk1r, x0i) + MulQ24(wk1i, x0r);
    y2r       = MulQ24(wk1i, x2r) - MulQ24(wk1r, x2i);
    y2i       = MulQ24(wk1i, x2i) + MulQ24(wk1r, x2r);
    a[j0]     = y0r + y2r;
    a[j0 + 1] = y0i + y2i;
    a[j1]     = y0r - y2r;
    a[j1 + 1] = y0i - y2i;
    y0r       = MulQ24(wk1i, x1r) - MulQ24(wk1r, x1i);
    y0i       = MulQ24(wk1i, x1i) + MulQ24(wk1r, x1r);
    y2r       = MulQ24(wk1r, x3r) - MulQ24(wk1i, x3i);
    y2i       = MulQ24(wk1r, x3i) + MulQ24(wk1i, x3r);
    a[j2]     = y0r - y2r;
    a[j2 + 1] = y0i - y2i;
    a[j3]     = y0r + y2r;
    a[j3 + 1] = y0i + y2i;
}
