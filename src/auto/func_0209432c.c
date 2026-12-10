/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_027e0000;
extern u8 *data_0213e580;
extern u8 *data_02139fa4;

s32 func_0205871c(void *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_02018af8(void *a, s32 b, void *c, s32 d);
s32 func_0208b754(void *, s32);
void func_0208b394(void *);
void func_0208b358(void *);
void func_0208b2dc(void *);
s32 func_01ffaf60(void *, s32, s32);
void func_01ffabc8(void *, s32, s32);

s32 func_0209432c(u8 *arg0, s32 arg1) {
    u8 *cp;
    u8 c;
    u8 *p;
    s32 i;
    s32 x;
    u8 *t;
    s32 v;

    p  = arg0;
    cp = arg0 + 0x10 + arg1;
    c  = *cp;
    if (c == 9 || c == 0xb) {
        if (*(s32 *) (*(u8 **) (arg0 + 4) + 0x134) == 0) {
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            *(u8 **) (*(u8 **) (data_0213e580 + 0xf8) + 0x134) = *(u8 **) (arg0 + 4);
            *(u8 **) (*(u8 **) (arg0 + 4) + 0x134)             = *(u8 **) (data_0213e580 + 0xf8);
            if (*cp == 9) {
                func_02018af8(*(u8 **) (arg0 + 4) + 0x128, 0xa, *(u8 **) (data_0213e580 + 0xf8), 2);
            } else {
                func_02018af8(*(u8 **) (arg0 + 4) + 0x128, 0xb, *(u8 **) (data_0213e580 + 0xf8), 2);
            }
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_0208b394(arg0);
            i = *(s32 *) (arg0 + 8);
            x = *(s32 *) (arg0 + 0xc);
            while (i > x) {
                t = p + (i - 1);
                v = t[0x10];
                t = p + i;
                i -= 1;
                t[0x10] = v;
                x       = *(s32 *) (arg0 + 0xc);
            }
            t                     = p + x;
            t[0x10]               = 0xa;
            *(s32 *) (arg0 + 0xc) = *(s32 *) (arg0 + 0xc) + 1;
            *(s32 *) (arg0 + 8)   = *(s32 *) (arg0 + 8) + 1;
            return 5;
        }
        func_0205871c(data_02139fa4, 0xa1a, -1, 0, 0, 1);
        return 0;
    } else if (c == 0xa) {
        if (func_01ffaf60(*(u8 **) (data_0213e580 + 0xf8) + 0xe0, 8, 0) == 0) {
            return 0;
        }
        if (data_027e0000 == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
        func_01ffabc8(*(u8 **) (data_0213e580 + 0xf8) + 0xe0, 8, 0);
        if (data_027e0000 == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
        func_0208b358(arg0);
        func_0208b2dc(arg0);
        return 6;
    }
    return func_0208b754(arg0, arg1);
}
