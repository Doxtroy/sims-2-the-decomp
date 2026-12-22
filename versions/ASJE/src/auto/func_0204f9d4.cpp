/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 x, y;
    u16 touch;
    u16 validity;
} TPData;

typedef struct {
    u8 b0 : 1;
    u8 autoMode : 1;
    u8 touch : 1;
    u8 prevTouch : 1;
    u8 trig : 1;
    u8 release : 1;
    u8 disabled : 1;
    u8 b7 : 1;
    u8 pad1;
    TPData hist[5];
    TPData cur[4];
    u8 pts[5][2];
    u8 pressed;
    u8 idx;
} TP;

extern "C" {
u16 func_021011f0(void);
void func_02100e50(void *, void *);
void func_021012d8(void);
u32 func_02101280(void *);
}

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

extern "C" void func_0204f9d4(TP *tp) {
    TPData raw;
    s32 i;
    s32 latest;
    s32 k;

    if (tp->disabled == 1) {
        return;
    }
    if (tp->autoMode) {
        latest = func_021011f0();
        for (i = 0; i < 4; i++) {
            k = latest + i - 3;
            if (k < 0) {
                k += 5;
            }
            func_02100e50(&tp->cur[i], &tp->hist[k]);
        }
    } else {
        do {
            func_021012d8();
        } while (func_02101280(&raw) != 0);
        func_02100e50(&tp->cur[0], &raw);
    }
    tp->prevTouch = tp->touch;
    tp->touch     = (tp->cur[0].validity == 0 && tp->cur[0].touch != 0);
    tp->trig      = (tp->touch && !tp->prevTouch);
    tp->release   = (tp->prevTouch && !tp->touch);
    if (tp->cur[0].touch != 0 && tp->cur[0].validity == 0) {
        tp->pressed = 1;
        tp->idx++;
        CP_SetDiv32_32(tp->idx, 5);
        CP_WaitDiv();
        tp->idx             = CP_GetDivRemainder32();
        tp->pts[tp->idx][0] = tp->cur[0].x;
        tp->pts[tp->idx][1] = tp->cur[0].y;
    } else {
        tp->pressed = 0;
        tp->idx++;
        CP_SetDiv32_32(tp->idx, 5);
        CP_WaitDiv();
        tp->idx             = CP_GetDivRemainder32();
        tp->pts[tp->idx][0] = 0xFF;
        tp->pts[tp->idx][1] = 0xFF;
    }
}
