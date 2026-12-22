/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
s32 func_020117e8(...);
void func_02026c30(...);
void func_0201d10c(...);
void func_020269fc(...);
void func_02018ac4(...);
s32 func_0205892c(...);
s32 func_02083a14(...);
void func_020839c4(...);
void func_02064720(...);
s32 func_020524a8(...);
void func_02050a34(...);
void func_02087bc4(...);
extern u8 *data_0213df5c;
extern u8 *data_0213e0a8;
extern u8 *data_02139a84;

s32 func_0208d214(u8 *arg0) {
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

    if ((data_0213df5c + 0x24)[*(s32 *) (arg0 + 0x20)] >= 0xfa) {
        func_0205892c(data_02139a84, 0x98b, -1, 0, 0, 1);
        return 0;
    }
    h = *(s32 *) (data_0213e0a8 + 0xf8);
    func_02026c30(a);
    func_020117e8(h, 0x26, a, 0);
    func_0201d10c(b);
    *(s16 *) (b + 0x30) = 0x51;
    *(s32 *) (b + 0x10) = 0x16d;
    func_020117e8(h, 3, b, 0);
    func_020269fc(c);
    *(s16 *) (c + 0x30) = 0x50;
    *(u8 **) (c + 0x10) = *(u8 **) (arg0 + 4);
    *(s16 *) (c + 0x1c) = 0x13;
    *(u8 **) (c + 0x18) = *(u8 **) (arg0 + 4);
    *(s32 *) (c + 0x2c) = 0;
    func_020117e8(h, 8, c, 0);
    (data_0213df5c + 0x24)[*(s32 *) (arg0 + 0x20)]++;
    if (*(s32 *) (arg0 + 0x20) == 1) {
        r   = func_02083a14(data_0213df5c + 0x18);
        idx = r >> 5;
        if (((1 << (r & 0x1f)) & ((u32 *) (data_0213df5c + 0x20))[idx]) == 0) {
            ((u32 *) (data_0213df5c + 0x20))[idx] |= 1 << (r & 0x1f);
            cnt = 0;
            for (i = 0; i < 32; i++) {
                cnt += (*(u32 *) (data_0213df5c + 0x20) >> i) & 1;
            }
            if (cnt == 24) {
                func_0205892c(data_02139a84, 0x487, -1, 0, 0, 1);
                *(u32 *) data_0213df5c |= 0x10000;
                func_02064720(data_0213df5c, 0x49, 1);
                func_02050a34(func_020524a8(0x6f1));
                p                    = data_02139a84;
                *(s32 *) (p + 0xe38) = 0x994;
                *(s32 *) (p + 0xe3c) = -1;
                *(u8 *) (p + 0xe40)  = 0;
            } else {
                func_0205892c(data_02139a84, 0x486, -1, 0, 0, 1);
                g    = data_0213df5c;
                cnt2 = 0;
                for (j = 0; j < 32; j++) {
                    cnt2 += (*(u32 *) (g + 0x20) >> j) & 1;
                }
                if (cnt2 == 12) {
                    *(u32 *) g |= 0x8000;
                    func_02064720(data_0213df5c, 0x48, 1);
                    func_02050a34(func_020524a8(0x6f0));
                    p                    = data_02139a84;
                    *(s32 *) (p + 0xe38) = 0x994;
                    *(s32 *) (p + 0xe3c) = -1;
                    *(u8 *) (p + 0xe40)  = 0;
                }
            }
        }
        func_020839c4(data_0213df5c + 0x18);
    } else if (*(s32 *) (arg0 + 0x20) == 0 && *(u8 *) (data_0213df5c + 0x2f80) == 0) {
        func_02087bc4(data_0213e0a8, *(u8 **) (arg0 + 4));
    }
    if (*(s32 *) (arg0 + 0x20) == 0 || *(s32 *) (arg0 + 0x20) == 2) {
        g = data_0213df5c;
        for (k = 0; k < 15; k++) {
            if (((u8 **) (g + 0x210c))[k] == *(u8 **) (arg0 + 4)) {
                *(g + *(s32 *) (data_0213e0a8 + 0xf4) * 0xfc + k * 16 + 0x9d) = 1;
                break;
            }
        }
    }
    *(s32 *) (*(u8 **) (arg0 + 4) + 0x130) = 0;
    if (arg0 != 0) {
        ((VA *) arg0)->f1();
    }
    func_02018ac4(c);
    func_02018ac4(b);
    func_02018ac4(a);
    return 6;
}
}
