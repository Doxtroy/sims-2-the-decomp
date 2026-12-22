/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 data_0212f820;
extern u8 data_02117688;
void *func_02046814(s32, s32, s32);
void *func_020170c4(void *, s32);
void func_02049a88(void *, s32);
void func_02016708(void *, void *);
void func_020168a4(void *, s32);
s32 func_020f5d7c(s32, s32);
void func_020d5880(s32);

void func_020070b0(void *arg0) {
    volatile s32 sv[19];
    u8 *r5;
    u8 *r4;
    u8 *r2p;
    u8 *p;
    void *obj;
    void *vt;
    s32 x;
    s32 idx;
    s32 h;
    s32 b;
    s32 t;
    s32 tmp;
    s32 r4v;

    r5 = (u8 *) arg0;
    if (*(s32 *) (r5 + 0x2E8) == 0xA) {
        r4 = r5 + 0xC0;
        if (*(u8 *) (r5 + 0x2F1) == 1) {
            r4 = r5 + 0x188;
        }
        idx = *(s32 *) (r5 + 0x2E0);
        if (*(s32 *) (r4 + idx * 0x14 + 4) == 0) {
            goto L728c;
        }
        obj = func_02046814(0x74, 0, 4);
        if (obj != 0) {
            obj = func_020170c4(obj, 0);
        }
        *(void **) (r5 + 0x384) = obj;
        if (*(u8 *) (r5 + 0x304) == 0) {
            func_02049a88(*(void **) (r5 + 0x384), 5);
            func_02016708(*(void **) (r5 + 0x384), &data_0212f820);
            sv[0]                                            = 0x6C000;
            sv[8]                                            = 0x6C000;
            *(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x50) = 0x6C000;
            sv[1]                                            = 0x5000;
            sv[9]                                            = 0x5000;
            *(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x54) = 0x5000;
        } else {
            idx = *(s32 *) (r5 + 0x2E0);
            p   = *(u8 **) (r4 + idx * 0x14);
            h   = *(u16 *) p;
            if ((u32) h >= 9 && (u32) h <= 0x10) {
                func_02049a88(*(void **) (r5 + 0x384), 2);
            } else {
                func_02049a88(*(void **) (r5 + 0x384), 1);
            }
            idx = *(s32 *) (r5 + 0x2E0);
            p   = *(u8 **) (r4 + idx * 0x14);
            h   = *(u16 *) p;
            func_02016708(*(void **) (r5 + 0x384), (u8 *) &data_02117688 + h * 8);
            sv[2]                                            = 0xD0000;
            sv[10]                                           = 0xD0000;
            *(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x50) = 0xD0000;
            sv[3]                                            = 0x5000;
            sv[11]                                           = 0x5000;
            *(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x54) = 0x5000;
        }
        b = *(u8 *) (r5 + 0x2F9);
        if (b == 0) {
            func_020168a4(*(void **) (r5 + 0x384), 0);
        } else {
            func_020168a4(*(void **) (r5 + 0x384), 1);
        }
        idx    = *(s32 *) (r5 + 0x2E0);
        p      = r4 + idx * 0x14;
        tmp    = *(s32 *) (r5 + 0x2E8);
        x      = tmp << 12;
        r4     = (u8 *) *(s32 *) (p + 0xC);
        sv[5]  = x;
        sv[16] = x;
        t      = *(s32 *) (p + 8);
        tmp    = func_020f5d7c(*(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x50) - t, x);
        sv[4]  = tmp;
        sv[12] = tmp;
        *(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x60) = tmp;
        tmp                                              = *(s32 *) (r5 + 0x2E8);
        x                                                = tmp << 12;
        sv[7]                                            = x;
        sv[17]                                           = x;
        tmp    = func_020f5d7c(*(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x54) - (s32) r4, x);
        sv[6]  = tmp;
        sv[13] = tmp;
        *(s32 *) ((u8 *) *(void **) (r5 + 0x384) + 0x64) = tmp;
    }
L728c:
    if (*(s32 *) (r5 + 0x2E8) > 0) {
        obj = *(void **) (r5 + 0x384);
        if (obj != 0) {
            t                            = *(s32 *) ((u8 *) obj + 0x60);
            sv[14]                       = t;
            *(s32 *) ((u8 *) obj + 0x50) = *(s32 *) ((u8 *) obj + 0x50) - t;
            obj                          = *(void *volatile *) (r5 + 0x384);
            t                            = *(s32 *) ((u8 *) obj + 0x64);
            sv[15]                       = t;
            *(s32 *) ((u8 *) obj + 0x54) = *(s32 *) ((u8 *) obj + 0x54) - t;
        }
        *(s32 *) (r5 + 0x2E8) = *(s32 *) (r5 + 0x2E8) - 1;
        return;
    }
    b   = *(u8 *) (r5 + 0x2F1);
    r2p = r5 + 0xC0;
    if (b == 1) {
        r2p = r5 + 0x188;
    }
    idx = *(s32 *) (r5 + 0x2E0);
    p   = *(u8 **) (r2p + idx * 0x14 + 4);
    if (p != 0) {
        *(s32 *) (p + 4) = *(s32 *) (p + 4) | 1;
    }
    obj = *(void **) (r5 + 0x384);
    if (obj != 0) {
        if (obj != 0) {
            vt = *(void **) obj;
            ((void (*)(void *))(*(void **) ((u8 *) vt + 4)))(obj);
        }
        *(void **) (r5 + 0x384) = 0;
    }
    func_020d5880(0x122);
    *(u8 *) (r5 + 0x2F0)  = 1;
    *(s32 *) (r5 + 0x2E0) = -1;
}
