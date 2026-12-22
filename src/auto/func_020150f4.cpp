/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" void *func_0200b8ac(void *);
extern s32 data_02139280[];
extern void *data_021392fc[][32];
extern s32 data_027e0000;

typedef struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
} VA;

extern "C" {
void func_020150f4(u8 *arg0) {
    volatile s32 fr[18];
    s32 a, b, c, d, e, f;
    s32 z;
    s32 t0, t1, t2;

    if (((*(u32 *) (arg0 + 4) & 4) == 4) && (func_0200b8ac(arg0 + 0x24) != 0) &&
        (((u8 *) func_0200b8ac(arg0 + 0x24))[0x12] != 0)) {
        s32 idx               = data_027e0000;
        s32 o                 = data_02139280[idx];
        s32 n                 = ((volatile s32 *) data_02139280)[idx];
        data_02139280[idx]    = o + 1;
        data_021392fc[idx][n] = arg0;
    } else {
        s32 *lr = (s32 *) (arg0 + 0x78);
        fr[6]   = *(s32 *) (arg0 + 0x18);
        fr[7]   = *(s32 *) (arg0 + 0x14);
        fr[8]   = *(s32 *) (arg0 + 0x10);
        a       = *(s32 *) (arg0 + 0x78) + *(s32 *) (arg0 + 0x10);
        fr[14]  = a;
        b       = lr[1] + *(s32 *) (arg0 + 0x14);
        fr[15]  = b;
        c       = lr[2] + *(s32 *) (arg0 + 0x18);
        fr[16]  = c;
        t0      = *(volatile s32 *) (arg0 + 0x78);
        fr[9]   = t0;
        if (a != t0 || (t1 = *(s32 *) (arg0 + 0x7c), fr[10] = t1, b != t1) ||
            (t2 = *(s32 *) (arg0 + 0x80), fr[11] = t2, c != t2)) {
            d = 1;
        } else {
            d = 0;
        }
        if (d != 0) {
            *(s32 *) (arg0 + 0x78) = fr[14];
            t1                     = fr[15];
            fr[12]                 = t1;
            *(s32 *) (arg0 + 0x7c) = t1;
            t2                     = fr[16];
            fr[13]                 = t2;
            *(s32 *) (arg0 + 0x80) = t2;
            *(s8 *) (arg0 + 0xdc)  = 1;
        }
        z                      = 0;
        fr[2]                  = z;
        fr[1]                  = z;
        fr[0]                  = z;
        fr[3]                  = z;
        *(s32 *) (arg0 + 0x10) = z;
        z                      = fr[1];
        fr[4]                  = z;
        *(s32 *) (arg0 + 0x14) = z;
        z                      = fr[2];
        fr[5]                  = z;
        *(s32 *) (arg0 + 0x18) = z;
    }
    if ((*(u32 *) (arg0 + 4) & 0x20040) == 0x20040) {
        return;
    }
    ((VA *) arg0)->f5();
}
}
