/* compiler: 1.2/sp2p3 */
#include "m2c.h"
/* unprototyped callees: the asm leaves r1/r2 stale for 1-arg and 2-arg calls */
void func_020c8c24();
void func_020c7014();
void func_020c712c();
s32 func_020c717c();
s32 func_020c8bfc();
s32 func_02105338();
s32 func_020c5e38();
void func_020c5e64(void *);

extern u8 data_02135104;
extern u8 data_02135510;
extern u8 data_021356e0;
extern s32 data_02135a44[];
extern s32 data_02135a6c[];
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_02135b68;
extern u8 data_0213680c;
extern u8 data_02136830;
extern u8 data_02136850;
extern u8 data_02136880;
extern u8 data_02136894;
extern u8 data_021368cc;
extern u8 data_021368e0;
extern u16 data_02140028;
extern u16 data_02140038;
extern s32 data_02140050;
extern s32 data_0214005c;
extern s32 data_0214006c;

s32 func_020c5b88(void) {
    s32 e;
    s32 v2;
    s32 r;
    u16 res;
    enum {
        THREE = 3
    } three;
    enum {
        NINE = 9
    } nine;

    data_02140028 = 0;
    data_02140038 = 0x65;
    func_020c8c24(&data_02135b2c, data_02135a44[data_0214005c]);
    three         = THREE;
    data_0214005c = three;
    func_020c8c24(&data_02135b34, data_02135a44[three]);
    res = 1;
    func_020c8c24(&data_021368e0, &data_021356e0, func_020c717c());
    data_02140050 = 0x18;
    r             = func_02105338();
    if (r == 0x8000) {
        func_020c8c24(&data_021368cc, &data_021356e0, func_020c8bfc(3));
        func_020c7014(3);
        func_020c8c24(&data_02136894);
        func_020c712c(9);
        res = 3;
    } else if (r == 0) {
        func_020c8c24(&data_02136880, &data_021356e0, func_020c8bfc(0x16));
        func_020c7014(0x16);
        func_020c8c24(&data_02136850);
        func_020c712c(9);
        res = 0x18;
    } else {
        while (!((1 << (res - 1)) & r)) {
            res = res + 1;
            if ((u32) res > 0x10U) {
                res = 0x18;
                goto join;
            }
        }
        r = func_020c5e38(func_020c5e64, res);
        if (r != 2) {
            func_020c8c24(&data_02136830, r);
            res = (u16) r;
        } else {
            func_020c8c24(&data_0213680c);
            res = (u16) r;
        }
    }
join:
    if (res == 0x18) {
        e = 0x18;
        if (e >= 0 && (u32) e < 0x17U) {
            v2 = data_02135a6c[e];
        } else {
            v2 = (s32) &data_02135104;
        }
        func_020c8c24(&data_02135b68, &data_02135510, v2);
        if (data_0214005c != 9) {
            data_0214006c = e;
        }
        func_020c8c24(&data_02135b2c, data_02135a44[data_0214005c]);
        nine          = NINE;
        data_0214005c = nine;
        func_020c8c24(&data_02135b34, data_02135a44[nine]);
        return 0;
    }
    if (res != 2) {
        if ((s32) res >= 0 && res < 0x17U) {
            v2 = data_02135a6c[res];
        } else {
            v2 = (s32) &data_02135104;
        }
        func_020c8c24(&data_02135b68, &data_02135510, v2);
        if (data_0214005c != 9) {
            data_0214006c = (s32) res;
        }
        func_020c8c24(&data_02135b2c, data_02135a44[data_0214005c]);
        nine          = NINE;
        data_0214005c = nine;
        func_020c8c24(&data_02135b34, data_02135a44[nine]);
        return 0;
    }
    return 1;
}
