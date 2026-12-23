/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02121a28;
extern u8 data_02121c38;
extern u8 data_02121c48;
extern u8 data_0213df5c;

typedef struct {
    s32 a, b, c;
} T3;
typedef struct {
    s32 v;
} W;

s32 func_020f59a4(s32, s32);
static inline s32 Mk(volatile s32 *a, s32 v) {
    *a = v;
    return v;
}
static inline void St(volatile s32 *a, s32 v) {
    *a = v;
}
static inline s32 Ld(s32 *p) {
    return *p;
}
static inline s32 Mk0(s32 *a, s32 v) {
    *a = v;
    return v;
}

void func_0208582c(void *, s32, void *, W);

void func_02085cd8(u8 *arg0, s32 arg1) {
    s32 w[6];
    T3 loc;
    u8 **tbl;
    u8 *p;
    s32 i;
    s32 ib;
    u8 *pb;
    s32 ic;
    u8 *pc;
    s32 j;
    u8 *p2;
    s32 res;
    s32 s;
    s32 q;

    tbl = (u8 **) arg0;
    if (arg1 < 0x21) {
        p = &data_02121a28 + arg1 * 0x10;
        for (i = 0; i < 2; i++) {
            tbl[i] = p;
            p += 8;
        }
    } else if (arg1 == 0x21) {
        pb = &data_02121c38;
        for (ib = 0; ib < 2; ib++) {
            tbl[ib] = pb;
            pb += 8;
        }
    } else {
        pc = &data_02121c48;
        for (ic = 0; ic < 2; ic++) {
            tbl[ic] = pc;
            pc += 8;
        }
    }
    loc                     = *(T3 *) (*(u8 **) &data_0213df5c + 0x4808);
    s                       = loc.b * 0x3C + loc.a * 0xE10;
    res                     = func_020f59a4((*(volatile s32 *) &w[3] = 0x15180000, loc.c + s) << 12, w[4] = 0x15180000);
    *(volatile s32 *) &w[2] = res;
    *(volatile s32 *) &w[5] = res;
    *(volatile s32 *) &w[0] = res;
    *(volatile s32 *) &w[1] = res;
    *(s32 *) (arg0 + 0x78)  = res;
    p2                      = arg0 + 8;
    for (j = 0; j < 2; j++) {
        func_0208582c(arg0, (s32) tbl[j], p2, *(W *) (arg0 + 0x78));
        p2 += 0x38;
    }
}
