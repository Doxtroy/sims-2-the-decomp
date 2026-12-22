/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_020c8cec();
s32 func_02106b78();
s32 func_02106ec0();

extern u8 func_020c6e40;
extern u8 data_02135244;
extern u8 data_021358e4;
extern u8 data_02135b44;
extern u8 data_02135b84;
extern u8 data_02135bac;
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern u8 data_021361c8;
extern u8 data_021361e8;
extern u8 data_02136200;
extern u8 data_02136214;
extern u8 data_02136228;
extern u8 data_0213623c;
extern u8 data_02140160;
extern u8 data_02140240;
extern u8 data_021405a0;
extern s32 data_02140190;
extern s32 data_0214019c;
extern s32 data_021401a8;
extern s32 data_021401ac;

void func_020c6aa0(u8 *arg0) {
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
            r2 = ((u8 **) &data_02135bac)[h];
        } else {
            r2 = &data_02135244;
        }
        func_020c8cec(&data_02136214, &data_021358e4, r2);
        h2 = *(u16 *) (arg0 + 2);
        if (data_0214019c != 9) {
            data_021401ac = h2;
        }
        func_020c8cec(&data_02135c6c, ((u8 **) &data_02135b84)[data_0214019c]);
        f9            = 9;
        data_0214019c = f9;
        func_020c8cec(&data_02135c74, ((u8 **) &data_02135b84)[f9]);
        return;
    }
    h4 = *(u16 *) (arg0 + 4);
    k  = h4 - 0xA;
    switch (k) {
        case 0:
            if (data_021401a8 == 2) {
                cur = data_0214019c;
                if (cur == 4) {
                    func_020c8cec(&data_0213623c, &data_02135b44, cur);
                    data_02140190 = 0x2a;
                    func_020c8cec(&data_02135c6c, ((u8 **) &data_02135b84)[data_0214019c]);
                    f6            = 6;
                    data_0214019c = f6;
                    func_020c8cec(&data_02135c74, ((u8 **) &data_02135b84)[f6]);
                    t = func_02106ec0(&func_020c6e40, &data_02140240);
                    if (t != 2) {
                        if ((t >= 0) && ((u32) t < 0x17)) {
                            r2 = ((u8 **) &data_02135bac)[t];
                        } else {
                            r2 = &data_02135244;
                        }
                        func_020c8cec(&data_02136228, &data_02135b44, r2);
                        if (data_0214019c != 9) {
                            data_021401ac = t;
                        }
                        func_020c8cec(&data_02135c6c, ((u8 **) &data_02135b84)[data_0214019c]);
                        f9            = 9;
                        data_0214019c = f9;
                        func_020c8cec(&data_02135c74, ((u8 **) &data_02135b84)[f9]);
                        var_r0 = 0;
                    } else {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        return;
                    }
                    func_020c8cec(&data_02135c6c, ((u8 **) &data_02135b84)[data_0214019c]);
                    f9            = 9;
                    data_0214019c = f9;
                    func_020c8cec(&data_02135c74, ((u8 **) &data_02135b84)[f9]);
                    return;
                }
                if (cur == 6) {
                    return;
                }
                break;
            }
            if (data_021401a8 == 4) {
                t = func_02106b78(&data_021405a0, 0xD, 0xF, 0x7C, data_02140160);
                if (t != 0) {
                    if ((t >= 0) && ((u32) t < 0x17)) {
                        r2 = ((u8 **) &data_02135bac)[t];
                    } else {
                        r2 = &data_02135244;
                    }
                    func_020c8cec(&data_02136200, &data_021358e4, r2);
                    if (data_0214019c != 9) {
                        data_021401ac = t;
                    }
                    func_020c8cec(&data_02135c6c, ((u8 **) &data_02135b84)[data_0214019c]);
                    f9            = 9;
                    data_0214019c = f9;
                    func_020c8cec(&data_02135c74, ((u8 **) &data_02135b84)[f9]);
                    return;
                }
                func_020c8cec(&data_021361e8);
                func_020c8cec(&data_02135c6c, ((u8 **) &data_02135b84)[data_0214019c]);
                f5            = 5;
                data_0214019c = f5;
                func_020c8cec(&data_02135c74, ((u8 **) &data_02135b84)[f5]);
                break;
            }
            func_020c8cec(&data_02135c6c, ((u8 **) &data_02135b84)[data_0214019c]);
            f4            = 4;
            data_0214019c = f4;
            func_020c8cec(&data_02135c74, ((u8 **) &data_02135b84)[f4]);
            break;
        default:
            func_020c8cec(&data_021361c8, h4);
        case 1:
        case 2:
        case 3:
            break;
    }
    data_02140190 = 0x2d;
}
