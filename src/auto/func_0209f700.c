/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8x4;

M2C_UNK func_0203de9c(U16One, u16, s32, s32, s32, s32, s32, U16Pair, U8x4, s32); /* extern */
M2C_UNK func_0203d15c(s32, U16One);                 /* extern */
M2C_UNK func_0209f5f0(void *, s32, s32);            /* extern */
extern u8 data_02124c68;
extern u8 data_02124c6c;

void func_0209f700(void *arg0) {
    u8 *p;
    u8 *q;
    U16Pair sp18;
    U8x4 sp1C;

    p = (u8 *) arg0;
    if (p[0x34] == 0) {
        return;
    }
    q      = (u8 *) &sp1C;
    q[0]   = 0;
    q[1]   = 0;
    q[2]   = 0;
    q[3]   = 0;
    sp18.a = 8;
    sp18.b = 0xe;
    func_0203de9c(*(U16One *) (&data_02124c68 + p[0x2f] * 2), ((u16 *) *(void **) (p + 0x30))[p[0x2e]], 1, 0, 0, 0, 0x100,
                  sp18, sp1C, 1);
    func_0203d15c(1, *(U16One *) (&data_02124c68 + p[0x2f] * 2));
    p[0x2e] = (u8) (p[0x2e] + 1);
    if (((u16 *) *(void **) (p + 0x30))[p[0x2e]] == 0) {
        p[0x2e] = 0;
        switch (p[0x35]) {
            case 0:
                p[0x34] = 0;
                break;
            case 1:
            case 2:
                p[0x34] = 0;
                if (p[0x5e] == 0) {
                    func_0209f5f0(p, 1, 0);
                }
                break;
            case 3:
            case 4:
                p[0x35]               = 0;
                *(void **) (p + 0x30) = &data_02124c6c;
                break;
        }
    }
    if (p[0x2f] == 0) {
        p[0x2f] = 1;
    } else {
        p[0x2f] = 0;
    }
}
