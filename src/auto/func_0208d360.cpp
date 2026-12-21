/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
s32 func_020117e8(...);
void func_02026be8(...);
void func_0201d124(...);
void func_020269b4(...);
void func_02018acc(...);
s32 func_0205871c(...);
s32 func_02083b4c(...);
void func_02083afc(...);
void func_0206466c(...);
s32 func_02052258(...);
void func_02050a78(...);
void func_02087cdc(...);
extern u8 *data_0213e434;
extern u8 *data_0213e580;
extern u8 *data_02139fa4;

s32 func_0208d360(u8 *arg0) {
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

    if ((data_0213e434 + 0x24)[*(s32 *) (arg0 + 0x20)] >= 0xfa) {
        func_0205871c(data_02139fa4, 0x98b, -1, 0, 0, 1);
        return 0;
    }
    h = *(s32 *) (data_0213e580 + 0xf8);
    func_02026be8(a);
    func_020117e8(h, 0x26, a, 0);
    func_0201d124(b);
    *(s16 *) (b + 0x30) = 0x51;
    *(s32 *) (b + 0x10) = 0x16d;
    func_020117e8(h, 3, b, 0);
    func_020269b4(c);
    *(s16 *) (c + 0x30) = 0x50;
    *(u8 **) (c + 0x10) = *(u8 **) (arg0 + 4);
    *(s16 *) (c + 0x1c) = 0x13;
    *(u8 **) (c + 0x18) = *(u8 **) (arg0 + 4);
    *(s32 *) (c + 0x2c) = 0;
    func_020117e8(h, 8, c, 0);
    (data_0213e434 + 0x24)[*(s32 *) (arg0 + 0x20)]++;
    if (*(s32 *) (arg0 + 0x20) == 1) {
        r   = func_02083b4c(data_0213e434 + 0x18);
        idx = r >> 5;
        if (((1 << (r & 0x1f)) & ((u32 *) (data_0213e434 + 0x20))[idx]) == 0) {
            ((u32 *) (data_0213e434 + 0x20))[idx] |= 1 << (r & 0x1f);
            cnt = 0;
            for (i = 0; i < 32; i++) {
                cnt += (*(u32 *) (data_0213e434 + 0x20) >> i) & 1;
            }
            if (cnt == 24) {
                func_0205871c(data_02139fa4, 0x487, -1, 0, 0, 1);
                *(u32 *) data_0213e434 |= 0x10000;
                func_0206466c(data_0213e434, 0x49, 1);
                func_02050a78(func_02052258(0x6f1));
                p                    = data_02139fa4;
                *(s32 *) (p + 0xe38) = 0x994;
                *(s32 *) (p + 0xe3c) = -1;
                *(u8 *) (p + 0xe40)  = 0;
            } else {
                func_0205871c(data_02139fa4, 0x486, -1, 0, 0, 1);
                g    = data_0213e434;
                cnt2 = 0;
                for (j = 0; j < 32; j++) {
                    cnt2 += (*(u32 *) (g + 0x20) >> j) & 1;
                }
                if (cnt2 == 12) {
                    *(u32 *) g |= 0x8000;
                    func_0206466c(data_0213e434, 0x48, 1);
                    func_02050a78(func_02052258(0x6f0));
                    p                    = data_02139fa4;
                    *(s32 *) (p + 0xe38) = 0x994;
                    *(s32 *) (p + 0xe3c) = -1;
                    *(u8 *) (p + 0xe40)  = 0;
                }
            }
        }
        func_02083afc(data_0213e434 + 0x18);
    } else if (*(s32 *) (arg0 + 0x20) == 0 && *(u8 *) (data_0213e434 + 0x2f78) == 0) {
        func_02087cdc(data_0213e580, *(u8 **) (arg0 + 4));
    }
    if (*(s32 *) (arg0 + 0x20) == 0 || *(s32 *) (arg0 + 0x20) == 2) {
        g = data_0213e434;
        for (k = 0; k < 15; k++) {
            if (((u8 **) (g + 0x2104))[k] == *(u8 **) (arg0 + 4)) {
                *(g + *(s32 *) (data_0213e580 + 0xf4) * 0xfc + k * 16 + 0x95) = 1;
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
