/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_020117e8();
void func_02018acc(void *);
void func_02019cdc(void *);
void func_0201ca08(void *);
void func_0201d124(void *);
void func_02026be8(void *);

s32 func_0202b4f4(u8 *arg0, s32 arg1, u8 *arg2) {
    volatile s32 fr[8];
    u8 o20[0x3c];
    u8 o5c[0x30];
    u8 o8c[0x34];
    u8 oc0[0x1c];
    s32 t;
    u8 *e;
    u8 *r;

    switch (arg1) {
        case 0xa:
            func_0201d124(o20);
            func_02019cdc(o5c);
            func_0201ca08(o8c);
            func_02026be8(oc0);
            *(s32 *) (oc0 + 0x10) = 0;
            func_020117e8(arg2, 0x26, oc0, arg0);
            *(u8 **) (o20 + 0x20) = *(u8 **) (arg0 + 4);
            *(s16 *) (o20 + 0x30) = 0;
            o20[0x33]             = 1;
            func_020117e8(arg2, 3, o20, 0);
            *(s16 *) (o20 + 0x30) = 0x29;
            o20[0x33]             = 0;
            func_020117e8(arg2, 3, o20, 0);
            o20[0x33]             = 1;
            *(u8 **) (o20 + 0x20) = 0;
            *(s16 *) (o20 + 0x30) = 0;
            func_020117e8(arg2, 3, o20, 0);
            *(s16 *) (o20 + 0x30) = 0x52;
            o20[0x33]             = 0;
            func_020117e8(arg2, 3, o20, 0);
            e                     = *(u8 **) (arg0 + 4);
            r                     = e + 0x78;
            t                     = *(s32 *) (e + 0x78);
            fr[2]                 = t;
            *(s32 *) (o5c + 0x10) = t;
            t                     = *(s32 *) (r + 4);
            fr[3]                 = t;
            *(s32 *) (o5c + 0x14) = t;
            t                     = *(s32 *) (r + 8);
            fr[4]                 = t;
            *(s32 *) (o5c + 0x18) = t;
            *(s16 *) (o5c + 0x1c) = 7;
            func_020117e8(arg2, 0x10, o5c, 0);
            e                     = *(u8 **) (arg0 + 4);
            r                     = e + 0x78;
            t                     = *(s32 *) (e + 0x78);
            fr[5]                 = t;
            *(s32 *) (o8c + 0x10) = t;
            t                     = *(s32 *) (r + 4);
            fr[6]                 = t;
            *(s32 *) (o8c + 0x14) = t;
            t                     = *(s32 *) (r + 8);
            fr[0]                 = 0xa000;
            fr[1]                 = 0xa000;
            *(s32 *) (o8c + 0x24) = 0xa000;
            fr[7]                 = t;
            *(s32 *) (o8c + 0x18) = t;
            func_020117e8(arg2, 0x1b, o8c, 0);
            func_02018acc(oc0);
            func_02018acc(o8c);
            func_02018acc(o5c);
            func_02018acc(o20);
            return 2;
        default:
            return 0;
    }
}
