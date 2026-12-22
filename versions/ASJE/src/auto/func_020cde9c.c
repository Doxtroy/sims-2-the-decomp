/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_021278d4;
extern u8 data_021278f4;
extern s32 data_0213d728;
extern u8 data_0213d670[];

extern s32 func_020521e0(s32);
extern s32 func_020512c0(s32, s32, s32, s32, s32);
extern u8 *func_02046814(s32, s32, s32);
extern u8 *func_020170c4(u8 *, s32);
extern void func_02049a88(u8 *, s32);
extern void func_02016708(u8 *, void *);
extern void func_020168a4(u8 *, s32);
extern u8 *func_02046808(s32, s32, s32);
extern void func_0204630c(u8 *, s32, s32);
extern s32 func_0204e1b8(s32, s32, s32, s32);
extern void func_0204e610(s32, s32, s32, s32, u8 *, s32);
extern s32 func_0204e184(s32, s32, s32);

void func_020cde9c(u8 *a) {
    u8 fr[0x20];
    u8 *o;
    s32 h;
    s32 id;
    s32 ok;

    h                    = func_020512c0(1, 0x7f, 0xc, func_020521e0(0x7ea), 1);
    *(s32 *) (fr + 0x4)  = 0x50000;
    *(s32 *) (fr + 0x14) = 0x50000;
    *(s32 *) (fr + 0x0)  = 0xd2000;
    *(s32 *) (fr + 0x10) = 0xd2000;
    o                    = func_02046814(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x40) = o;
    func_02049a88(*(u8 **) (a + 0x40), 0);
    func_02016708(*(u8 **) (a + 0x40), &data_021278d4);
    *(s32 *) (*(u8 **) (a + 0x40) + 0x50) = *(s32 *) (fr + 0x10);
    *(s32 *) (*(u8 **) (a + 0x40) + 0x54) = *(s32 *) (fr + 0x14);
    func_020168a4(*(u8 **) (a + 0x40), 2);
    *(s32 *) (fr + 0xc)  = 0x50000;
    *(s32 *) (fr + 0x1c) = 0x50000;
    *(s32 *) (fr + 0x8)  = 0xd2000;
    *(s32 *) (fr + 0x18) = 0xd2000;
    o                    = func_02046814(0x74, 0, 4);
    if (o != 0) {
        o = func_020170c4(o, 0);
    }
    *(u8 **) (a + 0x48) = o;
    func_02049a88(*(u8 **) (a + 0x48), 3);
    func_02016708(*(u8 **) (a + 0x48), &data_021278f4);
    *(s32 *) (*(u8 **) (a + 0x48) + 0x50) = *(s32 *) (fr + 0x18);
    *(s32 *) (*(u8 **) (a + 0x48) + 0x54) = *(s32 *) (fr + 0x1c);
    func_020168a4(*(u8 **) (a + 0x48), 1);
    func_020512c0(h, 0x35, 0x62, func_020521e0(0x80b), 0);
    o                   = *(u8 **) (a + 0x48);
    *(u32 *) (o + 4)    = *(u32 *) (o + 4) | 0x10;
    *(u8 **) (a + 0xc4) = func_02046808(0x4400, 3, 4);
    func_0204630c(*(u8 **) (a + 0xc4), 0, 0x4400);
    id = *(s32 *) (a + 0xc0);
    if (func_0204e1b8(data_0213d728, 2, *(s32 *) (data_0213d670 + 0xa4), id) != 0) {
        func_0204e610(data_0213d728, 2, *(s32 *) (data_0213d670 + 0xa4), id, *(u8 **) (a + 0xc4), 0);
        func_0204e610(data_0213d728, 3, *(s32 *) (data_0213d670 + 0xa4), id,
                      *(u8 **) (a + 0xc4) + func_0204e184(data_0213d728, 2, 0), 0);
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        return;
    }
    o                   = *(u8 **) (a + 0xc4);
    *(s32 *) (a + 0xac) = 0;
    *(u8 **) (a + 0xb0) = o;
    *(u8 **) (a + 0xb4) = o;
    *(u8 **) (a + 0xb8) = o + 0x4400;
}
