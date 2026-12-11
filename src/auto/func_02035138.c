/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    volatile s32 w[6];
    s32 d[3];
} Fr;

extern u8 *data_0213e434;
extern s32 data_027e0000;
extern u8 data_027e0014;

void *func_0204561c(...);
void func_01ffc22c(...);
void func_02018af8(...);

void func_02035138(u8 *arg0) {
    s32 res;
    Fr f;
    u8 *n;
    u8 *e;
    u8 *o2;
    s32 *ov;
    s32 *ev;
    s32 x;
    s32 y;
    s32 z;
    s32 d0;
    s32 d1;
    s32 d2;
    s32 *rs;
    u8 a;
    u8 b;
    u8 c;

    res = 0;
    n   = (u8 *) func_0204561c(data_027e0000 * 0x34 + (s32) &data_027e0014);
    if (n != 0) {
        do {
            e = *(u8 **) n;
            if (*(u16 *) (e + 0xC) == 2 && *(s32 *) (data_0213e434 + *(u16 *) (e + 0xA) * 0x2C + 0x21EC) == 9) {
                f.w[1] = 0x9C4000;
                f.w[2] = 0x9C4000;
                o2     = *(u8 **) (arg0 + 4);
                ev     = (s32 *) (e + 0x78);
                ov     = (s32 *) (o2 + 0x78);
                z      = ov[2];
                f.w[5] = z;
                d2     = ev[2];
                y      = ov[1];
                f.w[4] = y;
                d2     = d2 - z;
                d1     = ev[1] - y;
                x      = *(s32 *) (o2 + 0x78);
                f.w[3] = x;
                d0     = *(s32 *) (e + 0x78) - x;
                f.d[0] = d0;
                f.d[1] = d1;
                f.d[2] = d2;
                rs     = (s32 *) &f;
                func_01ffc22c(rs, f.d);
                if (rs[0] < f.w[2]) {
                    a = 0;
                    func_02018af8(e + 0x128, 0x49, &a, 2);
                    if (a == 0) {
                        b = 0;
                        func_02018af8(e + 0x128, 0x47, &b, 2);
                        if (b != 0) {
                            c = 1;
                            func_02018af8(e + 0x128, 0x48, &c, 2);
                            if (c == 0) {
                                res = 1;
                                break;
                            }
                        }
                    }
                }
            }
            n = *(u8 **) (n + 4);
        } while (n != 0);
    }
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    *(u8 *) (*(u8 **) (arg0 + 0x28) + 5) = res;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}
