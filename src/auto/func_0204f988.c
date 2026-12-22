/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 x, y;
    u16 touch;
    u16 validity;
} TPData;

typedef struct {
    u8 flags;
    u8 pad1;
    TPData hist[5];
    TPData cur[4];
    u8 pts[5][2];
    u8 pressed;
    u8 idx;
} TP;

static inline void CP_SetDiv32_32(u32 numer, u32 denom) {
    *(volatile u16 *) 0x04000280 = 0;
    *(volatile u32 *) 0x04000290 = numer;
    *(volatile u64 *) 0x04000298 = denom;
}

static inline void CP_WaitDiv(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
}

static inline s32 CP_GetDivRemainder32(void) {
    return *(volatile s32 *) 0x040002A8;
}

/* Reads the current touch point and compares it with the oldest one of the 5-entry ring. */
s32 func_0204f988(TP *tp, u8 *cur, u8 *prev) {
    s32 ret;
    u8 x;
    u8 y;
    u8 *p;
    s32 n;
    s32 k;

    p       = tp->pts[tp->idx];
    x       = p[0];
    y       = p[1];
    cur[0]  = x;
    cur[1]  = y;
    prev[0] = x;
    prev[1] = y;
    ret     = 0;
    n       = tp->idx;
    CP_SetDiv32_32(n + 4, 5);
    CP_WaitDiv();
    k = CP_GetDivRemainder32();
    if (tp->pts[k][0] != 0xFF) {
        cur[0] = tp->pts[k][0];
        cur[1] = tp->pts[k][1];
        if (cur[0] != prev[0] || cur[1] != prev[1]) {
            ret = 1;
        }
    }
    return ret;
}
