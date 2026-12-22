/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02050acc(void *, s32);
s32 func_0205134c(s32, s32, s32, void *, s32);
void *func_020524a8(s32);
void func_020745ac(void *);
extern u8 *data_0213df5c;

void func_ov014_021497d0(s32 arg0, s32 arg1) {
    s32 sp4[4];
    s32 i;
    s32 r8;
    s32 v;
    s32 acc;
    s32 *p;

    acc = arg1;
    i   = 0;
    r8  = 0x23;
    do {
        v = *(s32 *) ((u32) data_0213df5c + (u32) i * 4 + 0x7c);
        if (v > 0x77359400 || v < 0) {
            func_02050acc(func_020524a8(0x7DB), 0);
        } else {
            func_020745ac(sp4);
            func_02050acc(sp4, 0);
        }
        acc = func_0205134c(acc, 0x36, r8, func_020524a8(i + 0x7DC), 0);
        r8 += 0x28;
        i += 1;
    } while (i < 4);
}
