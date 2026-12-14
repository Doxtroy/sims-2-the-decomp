/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02034adc(void *);
void func_020117d8(void *, s32, void *, s32);
void func_02018acc(void *);
void func_0201e774(void *);
void func_020bdb84(void *, s32);
void func_020bd908(void *, u16, s32, s32, s32);
void func_020bbee0(void *, void *);
void func_020bdb24(void *);
void *func_0204688c(s32, s32, s32);
void *func_0208fef0(void *, void *);
void *func_02097590(void *, void *);
void *func_0209865c(void *, void *);
void func_020d544c(s32);
void *func_020935c8(void *, void *);
void *func_02090514(void *, void *);
void *func_020936dc(void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void *func_0209541c(void *, void *);
s32 func_02064644(void *, s32);
void func_020f0dbc(void *, s32, s32);
void *func_02096148(void *, void *);
extern u16 data_0211785c[];
extern u16 data_02117874[];
extern u16 data_0211786c[];
extern u16 data_02117864[];
extern u8 *data_0213e434;

void func_0200ad3c(u8 *a) {
    void *p;
    u8 *q;
    s32 v;

    if (*(u16 *) (a + 0xc) == 1) {
        u32 b16[4];
        func_02034adc(b16);
        func_020117d8(a, 7, b16, 0);
        func_02018acc(b16);
        return;
    }
    {
        u32 b28[7];
        func_0201e774(b28);
        func_020117d8(a, 5, b28, 0);
        switch (*(u16 *) (a + 0xa)) {
            case 43: {
                u32 b[9];
                *(void **) (a + 0x130) = 0;
                *(u32 *) (a + 4) |= 0x20000;
                func_020bdb84(b, 0xffff);
                func_020bd908(b, 0x19f2, 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                func_020bdb24(b);
                break;
            }
            case 42: {
                u32 b[9];
                *(void **) (a + 0x130) = 0;
                *(u32 *) (a + 4) |= 0x20000;
                func_020bdb84(b, 0xffff);
                func_020bd908(b, 0x15c3, 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                func_020bdb24(b);
                break;
            }
            case 45:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_0208fef0(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) |= 0x20000;
                break;
            case 52:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_02097590(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 41:
            case 44:
            case 46:
            case 47:
            case 48:
            case 51:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_0209865c(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) |= 0x20000;
                break;
            case 28:
            case 29:
            case 30:
            case 31: {
                u32 b[9];
                func_020d544c(9);
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_020935c8(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdb84(b, 0xffff);
                func_020bd908(b, data_0211785c[*(u16 *) (a + 0xa) - 0x1c], 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                func_020bdb24(b);
                break;
            }
            case 24:
            case 25:
            case 26:
            case 27: {
                u32 b[9];
                func_020d544c(9);
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_020935c8(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdb84(b, 0xffff);
                func_020bd908(b, data_02117874[*(u16 *) (a + 0xa) - 0x18], 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                func_020bdb24(b);
                break;
            }
            case 36:
            case 37:
            case 38:
            case 39: {
                u32 b[9];
                v = *(s32 *) (data_0213e434 + 0x47a8);
                if (v == 0 || v >= 3) {
                    func_020d544c(0xd);
                }
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_020935c8(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdb84(b, 0xffff);
                func_020bd908(b, data_0211786c[*(u16 *) (a + 0xa) - 0x24], 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                func_020bdb24(b);
                break;
            }
            case 32:
            case 33:
            case 34:
            case 35: {
                u32 b[9];
                func_020d544c(8);
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_020935c8(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdb84(b, 0xffff);
                func_020bd908(b, data_02117864[*(u16 *) (a + 0xa) - 0x20], 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                func_020bdb24(b);
                break;
            }
            case 1:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_020935c8(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 40: {
                u32 b[9];
                func_020d544c(0xe);
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_020935c8(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdb84(b, 0xffff);
                func_020bd908(b, 0x1704, 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                func_020bdb24(b);
                break;
            }
            case 53: {
                u32 b[9];
                func_020bdb84(b, 0xffff);
                func_020bd908(b, 0x938, 0x40, 0x40, 4);
                func_020bbee0(a + 0x1a4, b);
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_02090514(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdb24(b);
                *(u32 *) (a + 4) &= ~0x800000;
                break;
            }
            case 54:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_02090514(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) &= ~0x800000;
                break;
            case 55:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_020936dc(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_02011090(a, 0xc8, 1, 1, 0);
                break;
            case 56:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_0209541c(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 13:
                if (func_02064644(data_0213e434, 0x23) == 0) {
                    q = *(u8 **) (a + 0x1a8);
                    func_020f0dbc(q + *(s32 *) (q + *(u16 *) (q + 0xe) + 0xc), 0, 0x1f0000);
                    *(u8 *) (a + 0x210) = 0x14;
                }
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_02096148(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            default:
                p = func_0204688c(0x20, 0, 4);
                if (p != 0) {
                    p = func_02096148(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
        }
        func_02018acc(b28);
    }
}
