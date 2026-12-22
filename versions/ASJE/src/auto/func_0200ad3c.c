/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02034a64(void *);
void func_020117d8(void *, s32, void *, s32);
void func_02018acc(void *);
void func_0201e6fc(void *);
void func_020bdabc(void *, s32);
void func_020bd840(void *, u16, s32, s32, s32);
void func_020bbe18(void *, void *);
void func_020bda5c(void *);
void *func_02046814(s32, s32, s32);
void *func_0208fe28(void *, void *);
void *func_020974c8(void *, void *);
void *func_02098594(void *, void *);
void func_020d5310(s32);
void *func_02093500(void *, void *);
void *func_0209044c(void *, void *);
void *func_02093614(void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void *func_02095354(void *, void *);
s32 func_020645cc(void *, s32);
void func_020f0c80(void *, s32, s32);
void *func_02096080(void *, void *);
extern u16 data_02117720[];
extern u16 data_02117738[];
extern u16 data_02117730[];
extern u16 data_02117728[];
extern u8 *data_0213e2f4;

void func_0200ad3c(u8 *a) {
    void *p;
    u8 *q;
    s32 v;

    if (*(u16 *) (a + 0xc) == 1) {
        u32 b16[4];
        func_02034a64(b16);
        func_020117d8(a, 7, b16, 0);
        func_02018acc(b16);
        return;
    }
    {
        u32 b28[7];
        func_0201e6fc(b28);
        func_020117d8(a, 5, b28, 0);
        switch (*(u16 *) (a + 0xa)) {
            case 43: {
                u32 b[9];
                *(void **) (a + 0x130) = 0;
                *(u32 *) (a + 4) |= 0x20000;
                func_020bdabc(b, 0xffff);
                func_020bd840(b, 0x19f2, 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                func_020bda5c(b);
                break;
            }
            case 42: {
                u32 b[9];
                *(void **) (a + 0x130) = 0;
                *(u32 *) (a + 4) |= 0x20000;
                func_020bdabc(b, 0xffff);
                func_020bd840(b, 0x15c3, 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                func_020bda5c(b);
                break;
            }
            case 45:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_0208fe28(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) |= 0x20000;
                break;
            case 52:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_020974c8(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 41:
            case 44:
            case 46:
            case 47:
            case 48:
            case 51:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02098594(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) |= 0x20000;
                break;
            case 28:
            case 29:
            case 30:
            case 31: {
                u32 b[9];
                func_020d5310(9);
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02093500(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdabc(b, 0xffff);
                func_020bd840(b, data_02117720[*(u16 *) (a + 0xa) - 0x1c], 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                func_020bda5c(b);
                break;
            }
            case 24:
            case 25:
            case 26:
            case 27: {
                u32 b[9];
                func_020d5310(9);
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02093500(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdabc(b, 0xffff);
                func_020bd840(b, data_02117738[*(u16 *) (a + 0xa) - 0x18], 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                func_020bda5c(b);
                break;
            }
            case 36:
            case 37:
            case 38:
            case 39: {
                u32 b[9];
                v = *(s32 *) (data_0213e2f4 + 0x47a8);
                if (v == 0 || v >= 3) {
                    func_020d5310(0xd);
                }
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02093500(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdabc(b, 0xffff);
                func_020bd840(b, data_02117730[*(u16 *) (a + 0xa) - 0x24], 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                func_020bda5c(b);
                break;
            }
            case 32:
            case 33:
            case 34:
            case 35: {
                u32 b[9];
                func_020d5310(8);
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02093500(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdabc(b, 0xffff);
                func_020bd840(b, data_02117728[*(u16 *) (a + 0xa) - 0x20], 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                func_020bda5c(b);
                break;
            }
            case 1:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02093500(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 40: {
                u32 b[9];
                func_020d5310(0xe);
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02093500(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bdabc(b, 0xffff);
                func_020bd840(b, 0x1704, 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                func_020bda5c(b);
                break;
            }
            case 53: {
                u32 b[9];
                func_020bdabc(b, 0xffff);
                func_020bd840(b, 0x938, 0x40, 0x40, 4);
                func_020bbe18(a + 0x1a4, b);
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_0209044c(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bda5c(b);
                *(u32 *) (a + 4) &= ~0x800000;
                break;
            }
            case 54:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_0209044c(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) &= ~0x800000;
                break;
            case 55:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02093614(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_02011090(a, 0xc8, 1, 1, 0);
                break;
            case 56:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02095354(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 13:
                if (func_020645cc(data_0213e2f4, 0x23) == 0) {
                    q = *(u8 **) (a + 0x1a8);
                    func_020f0c80(q + *(s32 *) (q + *(u16 *) (q + 0xe) + 0xc), 0, 0x1f0000);
                    *(u8 *) (a + 0x210) = 0x14;
                }
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02096080(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            default:
                p = func_02046814(0x20, 0, 4);
                if (p != 0) {
                    p = func_02096080(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
        }
        func_02018acc(b28);
    }
}
