/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_020117e8();
void func_02018acc(void *);
void func_02019cdc(void *);
void func_0201ca08(void *);
void func_0201d124(void *);
void func_0201d56c(void *);
void func_02019684(void *);
void func_02026be8(void *);
void func_020276c8(void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_0206466c(void *, s32, s32);
extern u8 *data_0213e434;

s32 func_0202b74c(u8 *arg0, s32 arg1, u8 *arg2) {
    volatile s32 fr[6];
    u8 o1c[0x34];
    u8 o50[0x30];
    u8 o80[0x3c];
    u8 obc[0x24];
    u8 oe0[0x18];
    u8 of8[0x1c];
    u8 o114[0x20];
    s32 t;
    u8 *e;
    u8 *r;

    switch (arg1) {
        case 0xa:
            func_0201ca08(o1c);
            func_02019cdc(o50);
            func_0201d124(o80);
            func_0201d56c(obc);
            func_02019684(oe0);
            func_02026be8(of8);
            func_020276c8(o114);
            *(u8 **) (oe0 + 0x10) = *(u8 **) (arg0 + 4);
            func_020117e8(arg2, 0x1e, oe0, 0);
            *(s16 *) (o114 + 0x14) = 0x39;
            *(u8 **) (o114 + 0x10) = *(u8 **) (arg0 + 4);
            *(u8 **) (o114 + 0x18) = arg2;
            func_020117e8(arg2, 0x21, o114, 0);
            *(s16 *) (obc + 0x10) = 0x14b;
            func_020117e8(arg2, 0x22, obc, 0);
            *(s16 *) (o80 + 0x30) = 0x2c;
            func_020117e8(arg2, 3, o80, 0);
            *(s16 *) (obc + 0x10) = 0x26;
            func_020117e8(arg2, 0x22, obc, 0);
            e                     = *(u8 **) (arg0 + 4);
            r                     = e + 0x78;
            t                     = *(s32 *) (e + 0x78);
            fr[0]                 = t;
            *(s32 *) (o50 + 0x10) = t;
            t                     = *(s32 *) (r + 4);
            fr[1]                 = t;
            *(s32 *) (o50 + 0x14) = t;
            t                     = *(s32 *) (r + 8);
            fr[2]                 = t;
            *(s32 *) (o50 + 0x18) = t;
            *(s16 *) (o50 + 0x1c) = 7;
            func_020117e8(arg2, 0x10, o50, 0);
            r                     = arg2 + 0x78;
            t                     = *(s32 *) (arg2 + 0x78);
            fr[3]                 = t;
            *(s32 *) (o1c + 0x10) = t;
            t                     = *(s32 *) (r + 4);
            fr[4]                 = t;
            *(s32 *) (o1c + 0x14) = t;
            t                     = *(s32 *) (r + 8);
            fr[5]                 = t;
            *(s32 *) (o1c + 0x18) = t;
            func_020117e8(arg2, 0x1b, o1c, 0);
            func_02018acc(o114);
            func_02018acc(of8);
            func_02018acc(oe0);
            func_02018acc(obc);
            func_02018acc(o80);
            func_02018acc(o50);
            func_02018acc(o1c);
            return 2;
        case 0x39:
            func_02011090(arg2, 0, 1, 1, 0);
            func_0206466c(data_0213e434, 0x24, 1);
            return 2;
        default:
            return 0;
    }
}
