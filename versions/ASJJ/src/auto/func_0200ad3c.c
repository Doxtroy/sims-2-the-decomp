/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02034b10(void *);
void func_020117d8(void *, s32, void *, s32);
void func_02018ac4(void *);
void func_0201e754(void *);
void func_020bd6b8(void *, s32);
void func_020bd43c(void *, u16, s32, s32, s32);
void func_020bba14(void *, void *);
void func_020bd658(void *);
void *func_020468a0(s32, s32, s32);
void *func_0208fdc8(void *, void *);
void *func_020973a0(void *, void *);
void *func_0209846c(void *, void *);
void func_020d4f38(s32);
void *func_020933c4(void *, void *);
void *func_020903ec(void *, void *);
void *func_020934d8(void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void *func_02095210(void *, void *);
s32 func_020646f8(void *, s32);
void func_020f08a8(void *, s32, s32);
void *func_02095f34(void *, void *);
extern u16 data_02117348[];
extern u16 data_02117360[];
extern u16 data_02117358[];
extern u16 data_02117350[];
extern u8 *data_0213df5c;

void func_0200ad3c(u8 *a) {
    void *p;
    u8 *q;
    s32 v;

    if (*(u16 *) (a + 0xc) == 1) {
        u32 b16[4];
        func_02034b10(b16);
        func_020117d8(a, 7, b16, 0);
        func_02018ac4(b16);
        return;
    }
    {
        u32 b28[7];
        func_0201e754(b28);
        func_020117d8(a, 5, b28, 0);
        switch (*(u16 *) (a + 0xa)) {
            case 43: {
                u32 b[9];
                *(void **) (a + 0x130) = 0;
                *(u32 *) (a + 4) |= 0x20000;
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, 0x19f2, 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                func_020bd658(b);
                break;
            }
            case 42: {
                u32 b[9];
                *(void **) (a + 0x130) = 0;
                *(u32 *) (a + 4) |= 0x20000;
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, 0x15c3, 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                func_020bd658(b);
                break;
            }
            case 45:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_0208fdc8(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) |= 0x20000;
                break;
            case 52:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020973a0(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 41:
            case 44:
            case 46:
            case 47:
            case 48:
            case 51:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_0209846c(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) |= 0x20000;
                break;
            case 28:
            case 29:
            case 30:
            case 31: {
                u32 b[9];
                func_020d4f38(9);
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020933c4(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, data_02117348[*(u16 *) (a + 0xa) - 0x1c], 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                func_020bd658(b);
                break;
            }
            case 24:
            case 25:
            case 26:
            case 27: {
                u32 b[9];
                func_020d4f38(9);
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020933c4(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, data_02117360[*(u16 *) (a + 0xa) - 0x18], 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                func_020bd658(b);
                break;
            }
            case 36:
            case 37:
            case 38:
            case 39: {
                u32 b[9];
                v = *(s32 *) (data_0213df5c + 0x47b0);
                if (v == 0 || v >= 3) {
                    func_020d4f38(0xd);
                }
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020933c4(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, data_02117358[*(u16 *) (a + 0xa) - 0x24], 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                func_020bd658(b);
                break;
            }
            case 32:
            case 33:
            case 34:
            case 35: {
                u32 b[9];
                func_020d4f38(8);
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020933c4(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, data_02117350[*(u16 *) (a + 0xa) - 0x20], 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                func_020bd658(b);
                break;
            }
            case 1:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020933c4(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 40: {
                u32 b[9];
                func_020d4f38(0xe);
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020933c4(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, 0x1704, 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                func_020bd658(b);
                break;
            }
            case 53: {
                u32 b[9];
                func_020bd6b8(b, 0xffff);
                func_020bd43c(b, 0x938, 0x40, 0x40, 4);
                func_020bba14(a + 0x1a4, b);
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020903ec(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_020bd658(b);
                *(u32 *) (a + 4) &= ~0x800000;
                break;
            }
            case 54:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020903ec(p, a);
                }
                *(void **) (a + 0x130) = p;
                *(u32 *) (a + 4) &= ~0x800000;
                break;
            case 55:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_020934d8(p, a);
                }
                *(void **) (a + 0x130) = p;
                func_02011090(a, 0xc8, 1, 1, 0);
                break;
            case 56:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_02095210(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            case 13:
                if (func_020646f8(data_0213df5c, 0x23) == 0) {
                    q = *(u8 **) (a + 0x1a8);
                    func_020f08a8(q + *(s32 *) (q + *(u16 *) (q + 0xe) + 0xc), 0, 0x1f0000);
                    *(u8 *) (a + 0x210) = 0x14;
                }
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_02095f34(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
            default:
                p = func_020468a0(0x20, 0, 4);
                if (p != 0) {
                    p = func_02095f34(p, a);
                }
                *(void **) (a + 0x130) = p;
                break;
        }
        func_02018ac4(b28);
    }
}
