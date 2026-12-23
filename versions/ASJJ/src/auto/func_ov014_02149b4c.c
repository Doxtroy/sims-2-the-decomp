/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
extern u8 data_ov014_0214b12c[];
extern u8 data_ov014_0214b130[];
s32 func_020733e0(u8 *);
void func_02050984(s32, s32);
u8 *func_020524a8(s32);
s32 func_0205134c(s32, s32, s32, u8 *, s32);
void func_020745ac(s32 *, s32);
void func_02050acc(void *, s32);

void func_ov014_02149b4c(s32 unused, s32 arg1) {
    s32 sp4[4];
    s32 r5;
    s32 zero;
    s32 r4;
    s32 d;
    s32 m;

    func_02050984(func_020733e0(data_0213df5c + 0x4200), 0);
    r4 = func_0205134c(arg1, 0x5B, 0x21, func_020524a8(0x7D6), 0);
    func_020745ac(sp4, *(s32 *) (data_0213df5c + 0x8c));
    func_02050acc(sp4, 0);
    r5 = func_0205134c(r4, 0x5B, 0x41, func_020524a8(0x7D7), 0);
    if (*(s32 *) (data_0213df5c + 0x2008 + 0xF64) == 0xF423F) {
        func_02050acc(func_020524a8(0x7DB), 0);
    } else {
        func_020745ac(sp4, *(s32 *) (data_0213df5c + 0x2008 + 0xF64));
        func_02050acc(sp4, 0);
    }
    r5 = func_0205134c(r5, 0x5B, 0x61, func_020524a8(0x7D8), zero = 0);
    if (*(s32 *) (data_0213df5c + 0x2008 + 0xF68) == 0xF423F) {
        func_02050acc(func_020524a8(0x7DB), zero);
    } else {
        func_020745ac(sp4, *(s32 *) (data_0213df5c + 0x2008 + 0xF68));
        func_02050acc(sp4, zero);
    }
    r4 = func_0205134c(r5, 0x5B, 0x81, func_020524a8(0x7D9), zero);
    d  = *(s32 *) (data_0213df5c + 0x2008 + 0xF64) - *(s32 *) (data_0213df5c + 0x2008 + 0xF68);
    m  = -1;
    if (d < 0) {
        d = d * m;
        func_02050acc(data_ov014_0214b12c, 0);
    } else {
        func_02050acc(data_ov014_0214b130, 0);
    }
    func_020745ac(sp4, d);
    func_02050acc(sp4, 1);
    func_0205134c(r4, 0x5B, 0xA1, func_020524a8(0x7DA), 0);
}
