/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
s32 func_020117e8(...);
void func_02026b70(...);
void func_0201d0ac(...);
void func_0202693c(...);
void func_02018acc(...);
s32 func_020586a4(...);
s32 func_02083ad4(...);
void func_02083a84(...);
void func_020645f4(...);
s32 func_020521e0(...);
void func_02050a00(...);
void func_02087c64(...);
extern u8 *data_0213e2f4;
extern u8 *data_0213e440;
extern u8 *data_02139e64;

s32 func_0208d2ec(u8 *arg0) {
    s32 idx;
    s32 cnt;
    s32 cnt2;
    s32 k;
    u8 a[0x1c];
    u8 b[0x3c];
    u8 c[0x4c];
    s32 h;
    s32 r;
    s32 i;
    s32 j;
    u8 *g;
    u8 *p;

    if ((data_0213e2f4 + 0x24)[*(s32 *) (arg0 + 0x20)] >= 0xfa) {
        func_020586a4(data_02139e64, 0x98b, -1, 0, 0, 1);
        return 0;
    }
    h = *(s32 *) (data_0213e440 + 0xf8);
    func_02026b70(a);
    func_020117e8(h, 0x26, a, 0);
    func_0201d0ac(b);
    *(s16 *) (b + 0x30) = 0x51;
    *(s32 *) (b + 0x10) = 0x16d;
    func_020117e8(h, 3, b, 0);
    func_0202693c(c);
    *(s16 *) (c + 0x30) = 0x50;
    *(u8 **) (c + 0x10) = *(u8 **) (arg0 + 4);
    *(s16 *) (c + 0x1c) = 0x13;
    *(u8 **) (c + 0x18) = *(u8 **) (arg0 + 4);
    *(s32 *) (c + 0x2c) = 0;
    func_020117e8(h, 8, c, 0);
    (data_0213e2f4 + 0x24)[*(s32 *) (arg0 + 0x20)]++;
    if (*(s32 *) (arg0 + 0x20) == 1) {
        r   = func_02083ad4(data_0213e2f4 + 0x18);
        idx = r >> 5;
        if (((1 << (r & 0x1f)) & ((u32 *) (data_0213e2f4 + 0x20))[idx]) == 0) {
            ((u32 *) (data_0213e2f4 + 0x20))[idx] |= 1 << (r & 0x1f);
            cnt = 0;
            for (i = 0; i < 32; i++) {
                cnt += (*(u32 *) (data_0213e2f4 + 0x20) >> i) & 1;
            }
            if (cnt == 24) {
                func_020586a4(data_02139e64, 0x487, -1, 0, 0, 1);
                *(u32 *) data_0213e2f4 |= 0x10000;
                func_020645f4(data_0213e2f4, 0x49, 1);
                func_02050a00(func_020521e0(0x6f1));
                p                    = data_02139e64;
                *(s32 *) (p + 0xe38) = 0x994;
                *(s32 *) (p + 0xe3c) = -1;
                *(u8 *) (p + 0xe40)  = 0;
            } else {
                func_020586a4(data_02139e64, 0x486, -1, 0, 0, 1);
                g    = data_0213e2f4;
                cnt2 = 0;
                for (j = 0; j < 32; j++) {
                    cnt2 += (*(u32 *) (g + 0x20) >> j) & 1;
                }
                if (cnt2 == 12) {
                    *(u32 *) g |= 0x8000;
                    func_020645f4(data_0213e2f4, 0x48, 1);
                    func_02050a00(func_020521e0(0x6f0));
                    p                    = data_02139e64;
                    *(s32 *) (p + 0xe38) = 0x994;
                    *(s32 *) (p + 0xe3c) = -1;
                    *(u8 *) (p + 0xe40)  = 0;
                }
            }
        }
        func_02083a84(data_0213e2f4 + 0x18);
    } else if (*(s32 *) (arg0 + 0x20) == 0 && *(u8 *) (data_0213e2f4 + 0x2f78) == 0) {
        func_02087c64(data_0213e440, *(u8 **) (arg0 + 4));
    }
    if (*(s32 *) (arg0 + 0x20) == 0 || *(s32 *) (arg0 + 0x20) == 2) {
        g = data_0213e2f4;
        for (k = 0; k < 15; k++) {
            if (((u8 **) (g + 0x2104))[k] == *(u8 **) (arg0 + 4)) {
                *(g + *(s32 *) (data_0213e440 + 0xf4) * 0xfc + k * 16 + 0x95) = 1;
                break;
            }
        }
    }
    *(s32 *) (*(u8 **) (arg0 + 4) + 0x130) = 0;
    if (arg0 != 0) {
        ((VA *) arg0)->f1();
    }
    func_02018acc(c);
    func_02018acc(b);
    func_02018acc(a);
    return 6;
}
}
