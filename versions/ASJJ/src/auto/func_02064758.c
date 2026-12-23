/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_0213e0a8;
extern s32 data_0213d290;
extern s32 data_0213d298;

void func_02064da4(void *o, void *p);
void func_0204d234(void *p, s32 n);
void func_0205ec78(void *p);
void func_02083634(void *p);
void func_020775d8(void *p);
void func_02072ec0(void *p);
void func_02082b48(void *p);
void func_0207853c(void *p);
void func_020746cc(void *p);
void func_02074694(void *p);
void func_0205e034(void *p);
void func_020a3940(void *p);
void func_02075af0(void *p);
void func_0205ef6c(void *p);
void func_02063868(void *p);
void func_02073fb4(void *p);
void func_02089ce4(void *p);

void func_02064758(u8 *arg0) {
    volatile s32 fr[4];
    s32 *lr;
    s32 i;
    s32 t;
    u8 *r5;

    arg0[0x50]                      = (u8) * (s32 *) ((u8 *) data_0213e0a8 + 0xf4);
    lr                              = *(s32 **) ((u8 *) data_0213e0a8 + 0xf8);
    t                               = lr[0x78 / 4];
    lr                              = (s32 *) ((u8 *) lr + 0x78);
    fr[1]                           = t;
    *(volatile s32 *) (arg0 + 0x44) = t;
    t                               = lr[1];
    fr[2]                           = t;
    *(volatile s32 *) (arg0 + 0x48) = t;
    t                               = lr[2];
    fr[3]                           = t;
    *(volatile s32 *) (arg0 + 0x4c) = t;
    func_02064da4(arg0, (u8 *) &data_0213d298 + *(s32 *) ((u8 *) &data_0213d290 + 0xa4) * 0x30);
    func_0204d234(arg0, 3);
    func_0204d234(arg0 + 4, 7);
    func_0204d234(arg0 + 0x481c, 0xb);
    func_0204d234(arg0 + 0x47a8, 4);
    func_0204d234(arg0 + 0x4684, 0x30);
    func_0204d234(arg0 + 0x47b4, 0x28);
    func_0205ec78(arg0 + 0xc);
    func_02083634(arg0 + 0x18);
    func_020775d8(arg0 + 0x2f80);
    func_02072ec0(arg0 + 0x4200);
    func_02082b48(arg0 + 0x2fac);
    func_0207853c(arg0 + 0x21e4);
    func_020746cc(arg0 + 0x216c);
    func_02074694(arg0 + 0x2f68);
    func_0205e034(arg0 + 0x3038);
    func_020a3940(arg0 + 0x31d0);
    func_02075af0(arg0 + 0x41ec);
    func_0205ef6c(arg0 + 0x4538);
    func_02063868(arg0 + 0x4628);
    func_02073fb4(arg0 + 0x45ec);
    func_02089ce4(arg0 + 0x4650);
    i  = 0;
    r5 = arg0 + 0x46e4;
    do {
        func_0204d234(r5, 0x40);
        i  = i + 1;
        r5 = r5 + 0x40;
    } while (i < 3);
    fr[0] = 0x75bcd15;
    func_0204d234(fr, 4);
}
