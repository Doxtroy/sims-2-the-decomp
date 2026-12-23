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

void func_020e4424(s32 n, s32 *a, s32 nc, s32 *c) {
    s32 j, k, kk, ks, m;
    s32 wkr, wki, xr, xi, yr, yi;

    m  = n >> 1;
    ks = 2 * nc / m;
    kk = 0;
    for (j = 2; j < m; j += 2) {
        k = n - j;
        kk += ks;
        wkr = 0x800000 - c[nc - kk];
        wki = c[kk];
        xr  = a[j] - a[k];
        xi  = a[j + 1] + a[k + 1];
        yr  = MulQ24(wkr, xr) + MulQ24(wki, xi);
        yi  = MulQ24(wkr, xi) - MulQ24(wki, xr);
        a[j] -= yr;
        a[j + 1] -= yi;
        a[k] += yr;
        a[k + 1] -= yi;
    }
}
