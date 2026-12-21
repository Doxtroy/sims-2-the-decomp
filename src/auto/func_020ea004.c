/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

s32 func_0210ee78(s32, s32);
s32 func_0210f330(s32);
s32 func_0210f378(s32, s32);
double func_0210f230(s32);
double func_0210c1b4(double);
double func_0210c8c4(double);
s32 func_0210d92c(double);
s32 func_0210f2b4(s32);
s64 func_0210f908(s64, s64);

static inline s32 fx_cos(s32 x) {
    return func_0210f2b4(func_0210f378(0x4B800000, func_0210d92c(func_0210c1b4(func_0210f230(x)))));
}

static inline s32 fx_sin(s32 x) {
    return func_0210f2b4(func_0210f378(0x4B800000, func_0210d92c(func_0210c8c4(func_0210f230(x)))));
}

void func_020ea004(s32 nw, s32 *ip, s32 *w) {
    s32 j, nwh, nw0, nw1;
    s32 delta, wn4r, d3, x;
    s32 wk1r, wk1i, wk3r, wk3i;

    ip[0] = nw;
    ip[1] = 1;
    if (nw > 2) {
        nwh   = nw >> 1;
        delta = func_0210ee78(0x3F490FDB, func_0210f330(nwh));
        wn4r  = fx_cos(func_0210f378(delta, func_0210f330(nwh)));
        w[0]  = 0x1000000;
        w[1]  = wn4r;
        if (nwh >= 4) {
            w[2] = func_0210f908(0x800000000000LL, fx_cos(func_0210f378(0x40000000, delta)));
            w[3] = func_0210f908(0x800000000000LL, fx_cos(func_0210f378(0x40C00000, delta)));
        }
        j = 4;
        if (j < nwh) {
            d3 = func_0210f378(0x40400000, delta);
            do {
                x                = func_0210f378(delta, func_0210f330(j));
                w[j]             = fx_cos(x);
                w[(u32) (j + 1)] = fx_sin(x);
                x                = func_0210f378(d3, func_0210f330(j));
                w[(u32) (j + 2)] = fx_cos(x);
                w[(u32) (j + 3)] = fx_sin(x);
                j += 4;
            } while (j < nwh);
        }
        nw0 = 0;
        while (nwh > 2) {
            nw1 = nw0 + nwh;
            nwh >>= 1;
            w[nw1]             = 0x1000000;
            w[(u32) (nw1 + 1)] = wn4r;
            if (nwh >= 4) {
                wk1r               = w[(u32) (nw0 + 4)];
                wk3r               = w[(u32) (nw0 + 6)];
                w[(u32) (nw1 + 2)] = func_0210f908(0x800000000000LL, wk1r);
                w[(u32) (nw1 + 3)] = func_0210f908(0x800000000000LL, wk3r);
            }
            for (j = 4; j < nwh; j += 4) {
                wk1r                   = w[(u32) (nw0 + 2 * j)];
                wk1i                   = w[(u32) (nw0 + 2 * j + 1)];
                wk3r                   = w[(u32) (nw0 + 2 * j + 2)];
                wk3i                   = w[(u32) (nw0 + 2 * j + 3)];
                w[(u32) (nw1 + j)]     = wk1r;
                w[(u32) (nw1 + j + 1)] = wk1i;
                w[(u32) (nw1 + j + 2)] = wk3r;
                w[(u32) (nw1 + j + 3)] = wk3i;
            }
            nw0 = nw1;
        }
    }
}
