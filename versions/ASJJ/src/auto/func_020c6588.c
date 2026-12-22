/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_020c87d4();
s32 func_02106664();
s32 func_021069ac();

extern u8 func_020c6928;
extern u8 data_02134d30;
extern u8 data_021353d0;
extern u8 data_02135630;
extern u8 data_02135670;
extern u8 data_02135698;
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_02135cb4;
extern u8 data_02135cd4;
extern u8 data_02135cec;
extern u8 data_02135d00;
extern u8 data_02135d14;
extern u8 data_02135d28;
extern u8 data_0213fc88;
extern u8 data_0213fd60;
extern u8 data_021400c0;
extern s32 data_0213fcb8;
extern s32 data_0213fcc4;
extern s32 data_0213fcd0;
extern s32 data_0213fcd4;

void func_020c6588(u8 *arg0) {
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
            r2 = ((u8 **) &data_02135698)[h];
        } else {
            r2 = &data_02134d30;
        }
        func_020c87d4(&data_02135d00, &data_021353d0, r2);
        h2 = *(u16 *) (arg0 + 2);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = h2;
        }
        func_020c87d4(&data_02135758, ((u8 **) &data_02135670)[data_0213fcc4]);
        f9            = 9;
        data_0213fcc4 = f9;
        func_020c87d4(&data_02135760, ((u8 **) &data_02135670)[f9]);
        return;
    }
    h4 = *(u16 *) (arg0 + 4);
    k  = h4 - 0xA;
    switch (k) {
        case 0:
            if (data_0213fcd0 == 2) {
                cur = data_0213fcc4;
                if (cur == 4) {
                    func_020c87d4(&data_02135d28, &data_02135630, cur);
                    data_0213fcb8 = 0x2a;
                    func_020c87d4(&data_02135758, ((u8 **) &data_02135670)[data_0213fcc4]);
                    f6            = 6;
                    data_0213fcc4 = f6;
                    func_020c87d4(&data_02135760, ((u8 **) &data_02135670)[f6]);
                    t = func_021069ac(&func_020c6928, &data_0213fd60);
                    if (t != 2) {
                        if ((t >= 0) && ((u32) t < 0x17)) {
                            r2 = ((u8 **) &data_02135698)[t];
                        } else {
                            r2 = &data_02134d30;
                        }
                        func_020c87d4(&data_02135d14, &data_02135630, r2);
                        if (data_0213fcc4 != 9) {
                            data_0213fcd4 = t;
                        }
                        func_020c87d4(&data_02135758, ((u8 **) &data_02135670)[data_0213fcc4]);
                        f9            = 9;
                        data_0213fcc4 = f9;
                        func_020c87d4(&data_02135760, ((u8 **) &data_02135670)[f9]);
                        var_r0 = 0;
                    } else {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        return;
                    }
                    func_020c87d4(&data_02135758, ((u8 **) &data_02135670)[data_0213fcc4]);
                    f9            = 9;
                    data_0213fcc4 = f9;
                    func_020c87d4(&data_02135760, ((u8 **) &data_02135670)[f9]);
                    return;
                }
                if (cur == 6) {
                    return;
                }
                break;
            }
            if (data_0213fcd0 == 4) {
                t = func_02106664(&data_021400c0, 0xD, 0xF, 0x7C, data_0213fc88);
                if (t != 0) {
                    if ((t >= 0) && ((u32) t < 0x17)) {
                        r2 = ((u8 **) &data_02135698)[t];
                    } else {
                        r2 = &data_02134d30;
                    }
                    func_020c87d4(&data_02135cec, &data_021353d0, r2);
                    if (data_0213fcc4 != 9) {
                        data_0213fcd4 = t;
                    }
                    func_020c87d4(&data_02135758, ((u8 **) &data_02135670)[data_0213fcc4]);
                    f9            = 9;
                    data_0213fcc4 = f9;
                    func_020c87d4(&data_02135760, ((u8 **) &data_02135670)[f9]);
                    return;
                }
                func_020c87d4(&data_02135cd4);
                func_020c87d4(&data_02135758, ((u8 **) &data_02135670)[data_0213fcc4]);
                f5            = 5;
                data_0213fcc4 = f5;
                func_020c87d4(&data_02135760, ((u8 **) &data_02135670)[f5]);
                break;
            }
            func_020c87d4(&data_02135758, ((u8 **) &data_02135670)[data_0213fcc4]);
            f4            = 4;
            data_0213fcc4 = f4;
            func_020c87d4(&data_02135760, ((u8 **) &data_02135670)[f4]);
            break;
        default:
            func_020c87d4(&data_02135cb4, h4);
        case 1:
        case 2:
        case 3:
            break;
    }
    data_0213fcb8 = 0x2d;
}
