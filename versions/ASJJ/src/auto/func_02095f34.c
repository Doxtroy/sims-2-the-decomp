/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02133048;
extern u8 data_02133fec;
extern u32 data_0213df5c;
extern s32 func_02081e40(void *, s32, u16);
extern s32 func_020730a4(void *);
extern s32 func_020646f8(void *, s32);
extern void func_02095a98(void *, void *);

u8 *func_02095f34(u8 *arg0, void *arg1) {
    s32 i;
    s32 v;
    s32 lim;
    u8 *t;
    u8 *p;

    p                      = arg0;
    *(void **) arg0        = &data_02133048;
    *(void **) (arg0 + 4)  = arg1;
    *(s32 *) (arg0 + 8)    = 0;
    *(s32 *) (arg0 + 0xC)  = 0;
    *(s32 *) (arg0 + 0x14) = 0;
    arg0[0x1C]             = 1;
    *(void **) arg0        = &data_02133fec;
    if (func_02081e40((u8 *) data_0213df5c + 0x21e4, 0x8B8, *(u16 *) (*(u8 **) (arg0 + 4) + 0xA)) != 0 ||
        func_02081e40((u8 *) data_0213df5c + 0x21e4, 0x868, *(u16 *) (*(u8 **) (arg0 + 4) + 0xA)) != 0) {
        i   = *(s32 *) (p + 8);
        lim = *(s32 *) (p + 0xC);
        if (i > lim) {
            do {
                t = p + (i - 1);
                v = t[0x10];
                t = p + i;
                i -= 1;
                t[0x10] = v;
                lim     = *(s32 *) (p + 0xC);
            } while (i > lim);
        }
        t                     = p + lim;
        t[0x10]               = 0x4E;
        *(s32 *) (arg0 + 0xC) = *(s32 *) (arg0 + 0xC) + 1;
        *(s32 *) (arg0 + 8)   = *(s32 *) (arg0 + 8) + 1;
    } else if (func_02081e40((u8 *) data_0213df5c + 0x21e4, 0x87C, *(u16 *) (*(u8 **) (arg0 + 4) + 0xA)) != 0) {
    } else if (*(u16 *) (*(u8 **) (arg0 + 4) + 0xA) == 0xD && func_020730a4((u8 *) data_0213df5c + 0x4200) == 0 &&
               func_020646f8((void *) data_0213df5c, 0x26) != 0) {
        i   = *(s32 *) (p + 8);
        lim = *(s32 *) (p + 0xC);
        if (i > lim) {
            do {
                t = p + (i - 1);
                v = t[0x10];
                t = p + i;
                i -= 1;
                t[0x10] = v;
                lim     = *(s32 *) (p + 0xC);
            } while (i > lim);
        }
        t                     = p + lim;
        t[0x10]               = 6;
        *(s32 *) (arg0 + 0xC) = *(s32 *) (arg0 + 0xC) + 1;
        *(s32 *) (arg0 + 8)   = *(s32 *) (arg0 + 8) + 1;
    } else {
        func_02095a98(arg0, arg1);
    }
    return arg0;
}
