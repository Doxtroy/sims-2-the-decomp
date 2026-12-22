/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* The original recursed into itself and the compiler inlined two levels of that recursion (with the
   out-of-line div helpers func_020d3c48/func_020d3c24/func_020d3c78 at the deeper levels); the inlined
   levels are written out here so this file emits only func_020d3a34. */

typedef struct {
    u8 pad[0x18];
    s32 x18;
    s32 x1c;
    u8 pad2[0x2d - 0x20];
    u8 x2d;
} Snd;

typedef struct {
    u8 pad[0x12];
    u16 x12;
} Cfg;

typedef struct {
    s32 f0;
    u8 *base;
    Snd *arr[3];
} Pool;

extern Snd *data_02141ff4;
extern Pool data_02141ff8;
extern Cfg data_02142368;

s32 func_020d3c24(void);
void func_020d3c48(u32 arg0, u32 arg1);
s32 func_020d3c78(s32 num, s32 den);

static inline s32 GetDiv(void) {
    volatile u16 *p = (volatile u16 *) 0x04000280;
    while (*p & 0x8000) {
    }
    return *(s32 *) 0x040002A0;
}

static inline void SetDiv(u32 arg0, u32 arg1) {
    volatile u32 *q;
    *(volatile u16 *) 0x04000280 = 0;
    *(volatile u32 *) 0x04000290 = arg0;
    q                            = (volatile u32 *) 0x04000298;
    *q                           = arg1;
    q[1]                         = 0;
}

static inline s32 Div(s32 num, s32 den) {
    SetDiv(num, den);
    return GetDiv();
}

void func_020d3a34(s32 idx) {
    Snd *p;
    s32 i;
    s32 j;
    s32 k;

    if (idx == 4) {
        for (i = 0; i < 3; i++) {
            if (i == 4) {
                for (j = 0; j < 3; j++) {
                    if (j == 4) {
                        for (k = 0; k < 3; k++) {
                            func_020d3a34(k);
                        }
                    } else {
                        p = data_02141ff8.arr[j];
                        if (p != NULL) {
                            data_02141ff4      = p;
                            data_02141ff4->x18 = func_020d3c78(data_02142368.x12 << 15, (p->x2d << 1) / 5) << 1;
                            data_02141ff4->x1c = data_02141ff4->x18;
                        }
                    }
                }
            } else {
                p = data_02141ff8.arr[i];
                if (p != NULL) {
                    data_02141ff4 = p;
                    func_020d3c48(data_02142368.x12 << 15, (p->x2d << 1) / 5);
                    data_02141ff4->x18 = func_020d3c24() << 1;
                    data_02141ff4->x1c = data_02141ff4->x18;
                }
            }
        }
        return;
    }
    p = data_02141ff8.arr[idx];
    if (p == NULL) {
        return;
    }
    data_02141ff4      = p;
    data_02141ff4->x18 = Div(data_02142368.x12 << 15, (p->x2d << 1) / 5) << 1;
    data_02141ff4->x1c = data_02141ff4->x18;
}
