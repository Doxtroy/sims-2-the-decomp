/* compiler: 1.2/sp2p3 */
#include "m2c.h"
/* unprototyped callees: the asm leaves r1/r2 stale for 1-arg and 2-arg calls */
void func_020c8cec();
void func_020c70dc();
void func_020c71f4();
s32 func_020c7244();
s32 func_020c8cc4();
s32 func_02105474();
s32 func_020c5f00();
void func_020c5f2c(void *);

extern u8 data_02135244;
extern u8 data_02135650;
extern u8 data_02135820;
extern s32 data_02135b84[];
extern s32 data_02135bac[];
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern u8 data_02135ca8;
extern u8 data_0213694c;
extern u8 data_02136970;
extern u8 data_02136990;
extern u8 data_021369c0;
extern u8 data_021369d4;
extern u8 data_02136a0c;
extern u8 data_02136a20;
extern u16 data_02140168;
extern u16 data_02140178;
extern s32 data_02140190;
extern s32 data_0214019c;
extern s32 data_021401ac;

s32 func_020c5c50(void) {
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

    data_02140168 = 0;
    data_02140178 = 0x65;
    func_020c8cec(&data_02135c6c, data_02135b84[data_0214019c]);
    three         = THREE;
    data_0214019c = three;
    func_020c8cec(&data_02135c74, data_02135b84[three]);
    res = 1;
    func_020c8cec(&data_02136a20, &data_02135820, func_020c7244());
    data_02140190 = 0x18;
    r             = func_02105474();
    if (r == 0x8000) {
        func_020c8cec(&data_02136a0c, &data_02135820, func_020c8cc4(3));
        func_020c70dc(3);
        func_020c8cec(&data_021369d4);
        func_020c71f4(9);
        res = 3;
    } else if (r == 0) {
        func_020c8cec(&data_021369c0, &data_02135820, func_020c8cc4(0x16));
        func_020c70dc(0x16);
        func_020c8cec(&data_02136990);
        func_020c71f4(9);
        res = 0x18;
    } else {
        while (!((1 << (res - 1)) & r)) {
            res = res + 1;
            if ((u32) res > 0x10U) {
                res = 0x18;
                goto join;
            }
        }
        r = func_020c5f00(func_020c5f2c, res);
        if (r != 2) {
            func_020c8cec(&data_02136970, r);
            res = (u16) r;
        } else {
            func_020c8cec(&data_0213694c);
            res = (u16) r;
        }
    }
join:
    if (res == 0x18) {
        e = 0x18;
        if (e >= 0 && (u32) e < 0x17U) {
            v2 = data_02135bac[e];
        } else {
            v2 = (s32) &data_02135244;
        }
        func_020c8cec(&data_02135ca8, &data_02135650, v2);
        if (data_0214019c != 9) {
            data_021401ac = e;
        }
        func_020c8cec(&data_02135c6c, data_02135b84[data_0214019c]);
        nine          = NINE;
        data_0214019c = nine;
        func_020c8cec(&data_02135c74, data_02135b84[nine]);
        return 0;
    }
    if (res != 2) {
        if ((s32) res >= 0 && res < 0x17U) {
            v2 = data_02135bac[res];
        } else {
            v2 = (s32) &data_02135244;
        }
        func_020c8cec(&data_02135ca8, &data_02135650, v2);
        if (data_0214019c != 9) {
            data_021401ac = (s32) res;
        }
        func_020c8cec(&data_02135c6c, data_02135b84[data_0214019c]);
        nine          = NINE;
        data_0214019c = nine;
        func_020c8cec(&data_02135c74, data_02135b84[nine]);
        return 0;
    }
    return 1;
}
