/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f0, f1, f2, f3, f4, f5, f6, f7;
} E8;
typedef struct {
    E8 e[12];
} G60;
typedef struct {
    u16 f0;
    u8 pad2[4];
    u8 f6;
    u8 pad7[3];
    u16 fa;
    u8 padc[0xC];
} E18;
typedef struct {
    E18 e[12];
} G120;
typedef struct {
    u16 *src;
    u16 *dst;
} Pair;
typedef struct {
    Pair p[2];
} T10;

extern T10 data_02139810[];
extern G60 data_02139830[];
extern u32 data_027e0000;
extern G120 data_021399f0[];
void func_0204625c(s32, u16 *, u16 *, s32, s32);

void func_0203eb9c(void) {
    u32 i;
    u32 j;
    E8 *p;
    E18 *q;
    Pair *s;
    s32 n;
    u8 b;
    u8 a;

    for (i = 0; i < 12; i++) {
        p = &data_02139830[data_027e0000].e[i];
        if ((p->f0 & 1) && (p->f0 & 2)) {
            p->f0 &= ~2;
            a = p->f3;
            b = p->f4;
            if (p->f0 & 4) {
                s = &data_02139810[data_027e0000].p[1];
            } else {
                s = &data_02139810[data_027e0000].p[0];
            }
            if (b == a) {
                func_0204625c(3, s->src + a, s->dst + a, p->f6 << 1, 0x10);
            } else {
                n = p->f5 - b + 1;
                func_0204625c(3, s->src + a, s->dst + b, n << 1, 0x10);
                n = p->f4 - p->f3;
                func_0204625c(3, s->src + (p->f5 - n + 1), s->dst + p->f3, n << 1, 0x10);
            }
        }
    }
    for (j = 0; j < 12; j++) {
        q = &data_021399f0[data_027e0000].e[j];
        if ((q->f0 & 1) && (q->f0 & 2)) {
            q->f0 &= ~2;
            if (q->f0 & 4) {
                s = &data_02139810[data_027e0000].p[1];
            } else {
                s = &data_02139810[data_027e0000].p[0];
            }
            func_0204625c(3, s->src + q->f6, s->dst + q->f6, q->fa << 1, 0x10);
        }
    }
}
