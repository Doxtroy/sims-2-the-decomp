/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK data_0213e434;

void func_02082b4c(void *, s32, void *);
void func_02018af8(void *, s32, void *, s32);
void func_020b9338(void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02011080(void *, void *, s32);
void func_01ffac40(void *, void *);
void func_020269b4(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02018acc(void *);

s32 func_0201ee38(u8 *arg0, u8 *arg1) {
    s32 fr[30];
    u8 *a2;
    u8 *base;
    u8 *c;
    s32 t;
    u8 *p;
    u8 *q;

    a2   = *(u8 **) (arg0 + 4);
    base = *(u8 **) &data_0213e434;
    func_02082b4c(base + 0x2FA4, *(u16 *) (a2 + 0xA), a2);
    *(volatile u8 *) &fr[0] = 1;
    func_02018af8(arg1 + 0x128, 0x13, &fr[0], 2);
    fr[5]                  = 0;
    fr[6]                  = 0;
    fr[7]                  = 0;
    c                      = *(u8 **) (arg0 + 4);
    q                      = arg1 + 0x14C;
    *(s32 *) (c + 0x10)    = 0;
    p                      = c + 0x10;
    t                      = fr[6];
    fr[1]                  = t;
    *(s32 *) (p + 4)       = t;
    t                      = fr[7];
    fr[2]                  = t;
    *(s32 *) (p + 8)       = t;
    fr[8]                  = 0;
    fr[9]                  = 0;
    fr[10]                 = 0;
    *(s32 *) (arg1 + 0x10) = 0;
    t                      = fr[9];
    fr[3]                  = t;
    *(s32 *) (arg1 + 0x14) = t;
    t                      = fr[10];
    fr[4]                  = t;
    *(s32 *) (arg1 + 0x18) = t;
    func_020b9338(q);
    func_02011090(arg1, 0, 1, 1, 0);
    func_02011080(arg1, *(void **) (arg0 + 4), 0);
    func_01ffac40(*(u8 **) (arg0 + 4) + 0xE0, arg0);
    func_020269b4(&fr[11]);
    *(volatile u16 *) &fr[18] = 0;
    fr[15]                    = (s32) arg1;
    fr[22]                    = 0;
    func_020117e8(*(void **) (arg0 + 4), 8, &fr[11], arg0);
    func_02018acc(&fr[11]);
    return 0;
}
