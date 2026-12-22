/* compiler: 1.2/sp2p3 */
#include "m2c.h"
/* unprototyped callees: the asm leaves r1/r2 stale for 1-arg and 2-arg calls */
void func_020c87d4();
void func_020c6bc4();
void func_020c6cdc();
s32 func_020c6d2c();
s32 func_020c87ac();
s32 func_02104f60();
s32 func_020c59e8();
void func_020c5a14(void *);

extern u8 data_02134d30;
extern u8 data_0213513c;
extern u8 data_0213530c;
extern s32 data_02135670[];
extern s32 data_02135698[];
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_02135794;
extern u8 data_02136438;
extern u8 data_0213645c;
extern u8 data_0213647c;
extern u8 data_021364ac;
extern u8 data_021364c0;
extern u8 data_021364f8;
extern u8 data_0213650c;
extern u16 data_0213fc90;
extern u16 data_0213fca0;
extern s32 data_0213fcb8;
extern s32 data_0213fcc4;
extern s32 data_0213fcd4;

s32 func_020c5738(void) {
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

    data_0213fc90 = 0;
    data_0213fca0 = 0x65;
    func_020c87d4(&data_02135758, data_02135670[data_0213fcc4]);
    three         = THREE;
    data_0213fcc4 = three;
    func_020c87d4(&data_02135760, data_02135670[three]);
    res = 1;
    func_020c87d4(&data_0213650c, &data_0213530c, func_020c6d2c());
    data_0213fcb8 = 0x18;
    r             = func_02104f60();
    if (r == 0x8000) {
        func_020c87d4(&data_021364f8, &data_0213530c, func_020c87ac(3));
        func_020c6bc4(3);
        func_020c87d4(&data_021364c0);
        func_020c6cdc(9);
        res = 3;
    } else if (r == 0) {
        func_020c87d4(&data_021364ac, &data_0213530c, func_020c87ac(0x16));
        func_020c6bc4(0x16);
        func_020c87d4(&data_0213647c);
        func_020c6cdc(9);
        res = 0x18;
    } else {
        while (!((1 << (res - 1)) & r)) {
            res = res + 1;
            if ((u32) res > 0x10U) {
                res = 0x18;
                goto join;
            }
        }
        r = func_020c59e8(func_020c5a14, res);
        if (r != 2) {
            func_020c87d4(&data_0213645c, r);
            res = (u16) r;
        } else {
            func_020c87d4(&data_02136438);
            res = (u16) r;
        }
    }
join:
    if (res == 0x18) {
        e = 0x18;
        if (e >= 0 && (u32) e < 0x17U) {
            v2 = data_02135698[e];
        } else {
            v2 = (s32) &data_02134d30;
        }
        func_020c87d4(&data_02135794, &data_0213513c, v2);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = e;
        }
        func_020c87d4(&data_02135758, data_02135670[data_0213fcc4]);
        nine          = NINE;
        data_0213fcc4 = nine;
        func_020c87d4(&data_02135760, data_02135670[nine]);
        return 0;
    }
    if (res != 2) {
        if ((s32) res >= 0 && res < 0x17U) {
            v2 = data_02135698[res];
        } else {
            v2 = (s32) &data_02134d30;
        }
        func_020c87d4(&data_02135794, &data_0213513c, v2);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = (s32) res;
        }
        func_020c87d4(&data_02135758, data_02135670[data_0213fcc4]);
        nine          = NINE;
        data_0213fcc4 = nine;
        func_020c87d4(&data_02135760, data_02135670[nine]);
        return 0;
    }
    return 1;
}
