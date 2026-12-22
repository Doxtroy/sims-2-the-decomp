/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_020c8c24();
s32 func_02106a3c();
s32 func_02106d84();

extern u8 func_020c6d78;
extern u8 data_02135104;
extern u8 data_021357a4;
extern u8 data_02135a04;
extern u8 data_02135a44;
extern u8 data_02135a6c;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_02136088;
extern u8 data_021360a8;
extern u8 data_021360c0;
extern u8 data_021360d4;
extern u8 data_021360e8;
extern u8 data_021360fc;
extern u8 data_02140020;
extern u8 data_02140100;
extern u8 data_02140460;
extern s32 data_02140050;
extern s32 data_0214005c;
extern s32 data_02140068;
extern s32 data_0214006c;

void func_020c69d8(u8 *arg0) {
    u8 *r2;
    s32 t;
    s32 k;
    s32 var_r0;
    u32 h;
    u32 h4;
    s32 cur;
    u32 h2;
    enum {
        F4 = 4
    } f4;
    enum {
        F5 = 5
    } f5;
    enum {
        F6 = 6
    } f6;
    enum {
        F9 = 9
    } f9;

    h = *(u16 *) (arg0 + 2);
    if (h != 0) {
        if (((s32) h >= 0) && (h < 0x17)) {
            r2 = ((u8 **) &data_02135a6c)[h];
        } else {
            r2 = &data_02135104;
        }
        func_020c8c24(&data_021360d4, &data_021357a4, r2);
        h2 = *(u16 *) (arg0 + 2);
        if (data_0214005c != 9) {
            data_0214006c = h2;
        }
        func_020c8c24(&data_02135b2c, ((u8 **) &data_02135a44)[data_0214005c]);
        f9            = 9;
        data_0214005c = f9;
        func_020c8c24(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
        return;
    }
    h4 = *(u16 *) (arg0 + 4);
    k  = h4 - 0xA;
    switch (k) {
        case 0:
            if (data_02140068 == 2) {
                cur = data_0214005c;
                if (cur == 4) {
                    func_020c8c24(&data_021360fc, &data_02135a04, cur);
                    data_02140050 = 0x2a;
                    func_020c8c24(&data_02135b2c, ((u8 **) &data_02135a44)[data_0214005c]);
                    f6            = 6;
                    data_0214005c = f6;
                    func_020c8c24(&data_02135b34, ((u8 **) &data_02135a44)[f6]);
                    t = func_02106d84(&func_020c6d78, &data_02140100);
                    if (t != 2) {
                        if ((t >= 0) && ((u32) t < 0x17)) {
                            r2 = ((u8 **) &data_02135a6c)[t];
                        } else {
                            r2 = &data_02135104;
                        }
                        func_020c8c24(&data_021360e8, &data_02135a04, r2);
                        if (data_0214005c != 9) {
                            data_0214006c = t;
                        }
                        func_020c8c24(&data_02135b2c, ((u8 **) &data_02135a44)[data_0214005c]);
                        f9            = 9;
                        data_0214005c = f9;
                        func_020c8c24(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
                        var_r0 = 0;
                    } else {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        return;
                    }
                    func_020c8c24(&data_02135b2c, ((u8 **) &data_02135a44)[data_0214005c]);
                    f9            = 9;
                    data_0214005c = f9;
                    func_020c8c24(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
                    return;
                }
                if (cur == 6) {
                    return;
                }
                break;
            }
            if (data_02140068 == 4) {
                t = func_02106a3c(&data_02140460, 0xD, 0xF, 0x7C, data_02140020);
                if (t != 0) {
                    if ((t >= 0) && ((u32) t < 0x17)) {
                        r2 = ((u8 **) &data_02135a6c)[t];
                    } else {
                        r2 = &data_02135104;
                    }
                    func_020c8c24(&data_021360c0, &data_021357a4, r2);
                    if (data_0214005c != 9) {
                        data_0214006c = t;
                    }
                    func_020c8c24(&data_02135b2c, ((u8 **) &data_02135a44)[data_0214005c]);
                    f9            = 9;
                    data_0214005c = f9;
                    func_020c8c24(&data_02135b34, ((u8 **) &data_02135a44)[f9]);
                    return;
                }
                func_020c8c24(&data_021360a8);
                func_020c8c24(&data_02135b2c, ((u8 **) &data_02135a44)[data_0214005c]);
                f5            = 5;
                data_0214005c = f5;
                func_020c8c24(&data_02135b34, ((u8 **) &data_02135a44)[f5]);
                break;
            }
            func_020c8c24(&data_02135b2c, ((u8 **) &data_02135a44)[data_0214005c]);
            f4            = 4;
            data_0214005c = f4;
            func_020c8c24(&data_02135b34, ((u8 **) &data_02135a44)[f4]);
            break;
        default:
            func_020c8c24(&data_02136088, h4);
        case 1:
        case 2:
        case 3:
            break;
    }
    data_02140050 = 0x2d;
}
