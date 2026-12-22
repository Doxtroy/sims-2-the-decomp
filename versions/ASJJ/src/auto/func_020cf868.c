/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
extern u8 *data_02139a84;
extern u8 *data_0213d43c;
extern u8 data_02127534[];

s32 func_0205892c(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020c7f78(void);
void func_020165b4(u8 *a, s32 b);
void func_020cd300(u8 *a);
void func_020ccffc(u8 *a);
void func_020ccc54(u8 *a);
void func_0204811c(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020cbce4(u8 *a);
void func_020ccb3c(u8 *a);
void func_020cbe4c(u8 *a);
void func_020cc038(u8 *a);
void func_020cc634(u8 *a);
void func_020c99a8(void);
void func_020d54a8(s32 a);

static inline s32 hit(u8 *q) {
    u16 y  = *(u16 *) (q + 0x2c);
    u16 rh = *(u16 *) (data_02127534 + 6);
    u16 rw = *(u16 *) (data_02127534 + 4);
    u16 ry = *(u16 *) (data_02127534 + 2);
    u16 rx = *(u16 *) (data_02127534 + 0);
    u16 x  = *(u16 *) (q + 0x2a);
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

static inline void leave(void) {
    func_0204811c(data_02139a84, 0x18, 0, 0, 0, 0);
    func_0204811c(data_02139a84, 0, 1, 0, 0, 0);
    func_020c99a8();
}

void func_020cf868(u8 *arg0) {
    u8 flag;
    u8 *st;
    s32 r;
    u8 *q;

    flag                = data_02139a84[0x19];
    data_02139a84[0x19] = 0;
    if (flag != 0 && *(s32 *) (data_02139a84 + 0x14) == 1) {
        if (arg0[0xcc] != 0) {
            func_0205892c(data_02139a84, 0x97e, 0x97c, 0, 3, 1);
            return;
        }
        *(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x428) = 5;
    }
    *(s32 *) (arg0 + 0x38) += 1;
    if (*(s32 *) (arg0 + 0x38) >= 0x14) {
        *(s32 *) (arg0 + 0x38) = 0;
        r                      = func_020c7f78();
        if (r != *(s32 *) (arg0 + 0x3c)) {
            *(s32 *) (arg0 + 0x3c) = r;
            func_020165b4(*(u8 **) (arg0 + 0x2c), (u8) (*(s32 *) (arg0 + 0x3c) + 1));
        }
    }
    switch (*(u32 *) (arg0 + 0x28)) {
        case 0:
            func_020cd300(arg0);
            break;
        case 1:
            func_020ccffc(arg0);
            break;
        case 2:
            func_020ccc54(arg0);
            break;
        case 3:
            if (*(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x228) == 0xb) {
                func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
                func_0204811c(data_02139a84, 0x30, 1, 8, 0, 0);
            } else if (func_020cbce4(arg0 + 0xa8) == 0) {
                *(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x428) = 0xb;
            } else {
                *(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x428) = 9;
            }
            break;
        case 4:
            func_020ccb3c(arg0);
            break;
        case 5:
            func_020cbe4c(arg0);
            break;
        case 6:
            func_020cc038(arg0);
            break;
        case 7:
            func_020cc634(arg0);
            break;
        case 8:
            st = *(u8 **) (data_0213df5c + 0x4000 + 0x7a4);
            if (*(s32 *) (st + 0x228) == 5) {
                leave();
            } else if (*(s32 *) (st + 0x274) == 5) {
                *(s32 *) (st + 0x428) = 5;
            }
            break;
    }
    q = data_0213d43c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    if (!hit(q)) {
        return;
    }
    *(s32 *) (*(u8 **) (arg0 + 0x30) + 4) |= 1;
    *(s32 *) (*(u8 **) (arg0 + 0x34) + 4) &= ~1;
    func_020d54a8(0x160);
    leave();
}
