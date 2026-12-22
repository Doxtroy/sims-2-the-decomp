/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e2f4;
extern u8 *data_02139e64;
extern u8 *data_0213d81c;
extern u8 data_021278cc[];

s32 func_020586a4(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020c83c8(void);
void func_020165bc(u8 *a, s32 b);
void func_020cd6d8(u8 *a);
void func_020cd3d4(u8 *a);
void func_020cd02c(u8 *a);
void func_02048090(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020cc0bc(u8 *a);
void func_020ccf14(u8 *a);
void func_020cc224(u8 *a);
void func_020cc410(u8 *a);
void func_020cca0c(u8 *a);
void func_020c9df8(void);
void func_020d5880(s32 a);

static inline s32 hit(u8 *q) {
    u16 y  = *(u16 *) (q + 0x2c);
    u16 rh = *(u16 *) (data_021278cc + 6);
    u16 rw = *(u16 *) (data_021278cc + 4);
    u16 ry = *(u16 *) (data_021278cc + 2);
    u16 rx = *(u16 *) (data_021278cc + 0);
    u16 x  = *(u16 *) (q + 0x2a);
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

static inline void leave(void) {
    func_02048090(data_02139e64, 0x18, 0, 0, 0, 0);
    func_02048090(data_02139e64, 0, 1, 0, 0, 0);
    func_020c9df8();
}

void func_020cfc40(u8 *arg0) {
    u8 flag;
    u8 *st;
    s32 r;
    u8 *q;

    flag                = data_02139e64[0x19];
    data_02139e64[0x19] = 0;
    if (flag != 0 && *(s32 *) (data_02139e64 + 0x14) == 1) {
        if (arg0[0xcc] != 0) {
            func_020586a4(data_02139e64, 0x97e, 0x97c, 0, 3, 1);
            return;
        }
        *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x428) = 5;
    }
    *(s32 *) (arg0 + 0x38) += 1;
    if (*(s32 *) (arg0 + 0x38) >= 0x14) {
        *(s32 *) (arg0 + 0x38) = 0;
        r                      = func_020c83c8();
        if (r != *(s32 *) (arg0 + 0x3c)) {
            *(s32 *) (arg0 + 0x3c) = r;
            func_020165bc(*(u8 **) (arg0 + 0x2c), (u8) (*(s32 *) (arg0 + 0x3c) + 1));
        }
    }
    switch (*(u32 *) (arg0 + 0x28)) {
        case 0:
            func_020cd6d8(arg0);
            break;
        case 1:
            func_020cd3d4(arg0);
            break;
        case 2:
            func_020cd02c(arg0);
            break;
        case 3:
            if (*(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x228) == 0xb) {
                func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
                func_02048090(data_02139e64, 0x30, 1, 8, 0, 0);
            } else if (func_020cc0bc(arg0 + 0xa8) == 0) {
                *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x428) = 0xb;
            } else {
                *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x428) = 9;
            }
            break;
        case 4:
            func_020ccf14(arg0);
            break;
        case 5:
            func_020cc224(arg0);
            break;
        case 6:
            func_020cc410(arg0);
            break;
        case 7:
            func_020cca0c(arg0);
            break;
        case 8:
            st = *(u8 **) (data_0213e2f4 + 0x4000 + 0x79c);
            if (*(s32 *) (st + 0x228) == 5) {
                leave();
            } else if (*(s32 *) (st + 0x26c) == 5) {
                *(s32 *) (st + 0x428) = 5;
            }
            break;
    }
    q = data_0213d81c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    if (!hit(q)) {
        return;
    }
    *(s32 *) (*(u8 **) (arg0 + 0x30) + 4) |= 1;
    *(s32 *) (*(u8 **) (arg0 + 0x34) + 4) &= ~1;
    func_020d5880(0x160);
    leave();
}
