/* compiler: 1.2/b56 -nointerworking -pragma "opt_addtogetherconstantpartsoftreeexpressions off" */
#include "m2c.h"

s32 _s32_div_f(s32, s32);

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

void func_020e472c(s32 n, s32 *a, s32 nc, s32 *c) {
    s32 j, k, kk, ks, m;
    s32 wkr, wki, xr;

    m  = n >> 1;
    ks = nc / n;
    kk = 0;
    for (j = 1; j < m; j++) {
        k = n - j;
        kk += ks;
        wkr  = c[kk] - c[nc - kk];
        wki  = c[kk] + c[nc - kk];
        xr   = MulQ24(wki, a[j]) - MulQ24(wkr, a[k]);
        a[j] = MulQ24(wkr, a[j]) + MulQ24(wki, a[k]);
        a[k] = xr;
    }
    a[m] = MulQ24(c[0], a[m]);
}
