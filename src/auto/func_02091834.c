/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_02064644(u8 *, s32);
s32 func_0207355c(u8 *, s32);
s32 func_02077a48(u8 *, s32);
extern u8 data_0213355c;
extern u8 data_02133ee4;
extern u8 *data_0213e434;
extern u8 *data_0213e580;

static inline void ins(u8 *p, s32 c) {
    s32 i;
    s32 v;
    u8 *t;

    i = *(s32 *) (p + 8);
    if (i > *(s32 *) (p + 0xC)) {
        do {
            t = p + (i - 1);
            v = t[0x10];
            t = p + i;
            i -= 1;
            t[0x10] = v;
        } while (i > *(s32 *) (p + 0xC));
    }
    t                  = p + *(s32 *) (p + 0xC);
    t[0x10]            = c;
    *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
    *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
}

u8 *func_02091834(u8 *arg0, u8 *arg1) {
    *(u8 **) arg0          = &data_0213355c;
    *(u8 **) (arg0 + 4)    = arg1;
    *(s32 *) (arg0 + 8)    = 0;
    *(s32 *) (arg0 + 0xC)  = 0;
    *(s32 *) (arg0 + 0x14) = 0;
    *(u8 *) (arg0 + 0x1C)  = 1;
    *(u8 **) arg0          = &data_02133ee4;
    switch (*(s32 *) (data_0213e580 + 0xF4)) {
        case 13:
            if (func_0207355c(data_0213e434 + 0x41F8, 0x13) != 0) {
                ins(arg0, 0x4D);
            }
            if (func_02064644(data_0213e434, 0x2E) == 0) {
                if (func_0207355c(data_0213e434 + 0x41F8, 0x14) != 0) {
                    ins(arg0, 0x4C);
                }
            } else if (func_02077a48(data_0213e434 + 0x2F78, 0x1F) != 0 && data_0213e434[0x5F] >= 5) {
                ins(arg0, 0x50);
            }
            ins(arg0, 0x4B);
            break;
        case 27:
            if (func_0207355c(data_0213e434 + 0x41F8, 0x13) != 0) {
                ins(arg0, 0x4D);
            }
            if (func_02064644(data_0213e434, 0x2E) == 0) {
                if (func_0207355c(data_0213e434 + 0x41F8, 0x14) != 0) {
                    ins(arg0, 0x4C);
                }
            } else if (func_02077a48(data_0213e434 + 0x2F78, 0x1F) != 0 && data_0213e434[0x5F] >= 5) {
                ins(arg0, 0x50);
            }
            ins(arg0, 0x4A);
            break;
        case 20:
            if (func_0207355c(data_0213e434 + 0x41F8, 0x13) != 0) {
                ins(arg0, 0x4D);
            }
            ins(arg0, 0x4B);
            ins(arg0, 0x4A);
            break;
        case 19:
            if (func_02064644(data_0213e434, 0x2E) == 0) {
                if (func_0207355c(data_0213e434 + 0x41F8, 0x14) != 0) {
                    ins(arg0, 0x4C);
                }
            } else if (func_02077a48(data_0213e434 + 0x2F78, 0x1F) != 0 && data_0213e434[0x5F] >= 5) {
                ins(arg0, 0x50);
            }
            ins(arg0, 0x4B);
            ins(arg0, 0x4A);
            break;
    }
    return arg0;
}
