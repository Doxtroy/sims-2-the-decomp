/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef void (*FP3)(s32, s32, s32);

typedef struct {
    u32 f0;
    u8 p4[0x24 - 4];
} X;

typedef struct {
    u8 p0[3];
    u8 flags;
    u8 p4[8];
    s32 a;
    s32 b;
    s32 c[3];
} Q;

typedef struct {
    X *xs;
    Q *qs;
    s32 f8;
    s32 *fc;
    u8 p10[0x28 - 0x10];
    u8 b28;
    u8 b29;
    u8 p2a[5];
    u8 b2f;
    u8 p30;
    u8 n31;
    u8 n32;
    u8 n33;
    u8 p34[7];
    u8 b3b;
} G;

typedef struct {
    FP3 cb;
    u8 *base;
    u8 p8[0xC];
    u32 used;
    u32 size;
} Pool;

extern G *data_021424d4;
extern Pool data_021424d8;
extern G *data_021424e0[];
extern u8 data_02142848[];

void func_020d0e9c(u8 i, u32 flags);
void func_0204649c(s32);
void func_020d4710(s32);

void func_020d43ec(s32 arg) {
    G *g;
    s32 k;
    s32 i;
    s32 j;
    Q *q;
    X *x;

    if (arg == 4) {
        for (i = 0; i < 3; i++) {
            func_020d43ec(i);
        }
        return;
    }
    g = data_021424e0[arg];
    if (g == NULL) {
        return;
    }
    data_021424d4 = g;
    if (data_021424d8.cb != NULL) {
        data_021424d8.cb(6, 0, 1);
        data_021424d4 = g;
    }
    if (data_021424d4->b28 == 1 || data_021424d4->b28 == 2) {
        for (k = data_02142848[0x10] - 1; k >= 0; k--) {
            if (data_021424d4->b3b == data_02142848[0x634 + k]) {
                func_020d0e9c(k, 0);
            }
        }
        data_021424d4->b28 = 0;
    }
    if (data_021424d4->b2f & 0x80) {
        if (data_021424d4->b29 & 4) {
            for (i = 1; i < data_021424d4->n31 + 1; i++) {
                q = &data_021424d4->qs[i];
                if (q->flags & 1) {
                    func_0204649c(q->a);
                }
                if (q->flags & 2) {
                    func_0204649c(q->b);
                }
                for (j = 0; j < 3; j++) {
                    if (q->flags & (4 << j)) {
                        func_0204649c(q->c[j]);
                    }
                }
            }
            for (i = 1; i < data_021424d4->n32 + 1; i++) {
                x = &data_021424d4->xs[i];
                if (x->f0 != 0) {
                    if (x->f0 & 0x80000000) {
                        func_0204649c(x->f0 << 1);
                    } else {
                        func_0204649c(x->f0);
                    }
                    x->f0 = 0;
                }
            }
            for (i = 0; i < data_021424d4->n33; i++) {
                func_0204649c(data_021424d4->fc[i]);
            }
            func_0204649c(data_021424d4->f8);
            data_021424d4->f8 = 0;
            func_0204649c((s32) data_021424d4->qs);
            data_021424d4->qs = NULL;
            func_0204649c((s32) data_021424d4->xs);
            data_021424d4->xs = NULL;
            func_0204649c((s32) data_021424d4->fc);
            data_021424d4->fc = NULL;
            func_0204649c((s32) data_021424e0[arg]);
            data_021424e0[arg] = NULL;
            data_021424d4      = NULL;
        } else {
            data_021424e0[arg] = NULL;
            data_021424d4      = NULL;
            data_021424d8.used = 0;
        }
    }
    if (arg == 1) {
        func_020d4710(0);
    }
}
