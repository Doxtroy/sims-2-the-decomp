/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e434;
extern u8 *data_02139fa4;
extern u8 *data_0213d95c;
extern u8 data_02127a08[];

s32 func_0205871c(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020c8490(void);
void func_020165bc(u8 *a, s32 b);
void func_020cd814(u8 *a);
void func_020cd510(u8 *a);
void func_020cd168(u8 *a);
void func_02048108(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020cc1f8(u8 *a);
void func_020cd050(u8 *a);
void func_020cc360(u8 *a);
void func_020cc54c(u8 *a);
void func_020ccb48(u8 *a);
void func_020c9ec0(void);
void func_020d59bc(s32 a);

static inline s32 hit(u8 *q) {
    u16 y  = *(u16 *) (q + 0x2c);
    u16 rh = *(u16 *) (data_02127a08 + 6);
    u16 rw = *(u16 *) (data_02127a08 + 4);
    u16 ry = *(u16 *) (data_02127a08 + 2);
    u16 rx = *(u16 *) (data_02127a08 + 0);
    u16 x  = *(u16 *) (q + 0x2a);
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

static inline void leave(void) {
    func_02048108(data_02139fa4, 0x18, 0, 0, 0, 0);
    func_02048108(data_02139fa4, 0, 1, 0, 0, 0);
    func_020c9ec0();
}

void func_020cfd7c(u8 *arg0) {
    u8 flag;
    u8 *st;
    s32 r;
    u8 *q;

    flag                = data_02139fa4[0x19];
    data_02139fa4[0x19] = 0;
    if (flag != 0 && *(s32 *) (data_02139fa4 + 0x14) == 1) {
        if (arg0[0xcc] != 0) {
            func_0205871c(data_02139fa4, 0x97e, 0x97c, 0, 3, 1);
            return;
        }
        *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x428) = 5;
    }
    *(s32 *) (arg0 + 0x38) += 1;
    if (*(s32 *) (arg0 + 0x38) >= 0x14) {
        *(s32 *) (arg0 + 0x38) = 0;
        r                      = func_020c8490();
        if (r != *(s32 *) (arg0 + 0x3c)) {
            *(s32 *) (arg0 + 0x3c) = r;
            func_020165bc(*(u8 **) (arg0 + 0x2c), (u8) (*(s32 *) (arg0 + 0x3c) + 1));
        }
    }
    switch (*(u32 *) (arg0 + 0x28)) {
        case 0:
            func_020cd814(arg0);
            break;
        case 1:
            func_020cd510(arg0);
            break;
        case 2:
            func_020cd168(arg0);
            break;
        case 3:
            if (*(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x228) == 0xb) {
                func_02048108(data_02139fa4, 0x2e, 0, 0, 0, 0);
                func_02048108(data_02139fa4, 0x30, 1, 8, 0, 0);
            } else if (func_020cc1f8(arg0 + 0xa8) == 0) {
                *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x428) = 0xb;
            } else {
                *(s32 *) (*(u8 **) (data_0213e434 + 0x4000 + 0x79c) + 0x428) = 9;
            }
            break;
        case 4:
            func_020cd050(arg0);
            break;
        case 5:
            func_020cc360(arg0);
            break;
        case 6:
            func_020cc54c(arg0);
            break;
        case 7:
            func_020ccb48(arg0);
            break;
        case 8:
            st = *(u8 **) (data_0213e434 + 0x4000 + 0x79c);
            if (*(s32 *) (st + 0x228) == 5) {
                leave();
            } else if (*(s32 *) (st + 0x26c) == 5) {
                *(s32 *) (st + 0x428) = 5;
            }
            break;
    }
    q = data_0213d95c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    if (!hit(q)) {
        return;
    }
    *(s32 *) (*(u8 **) (arg0 + 0x30) + 4) |= 1;
    *(s32 *) (*(u8 **) (arg0 + 0x34) + 4) &= ~1;
    func_020d59bc(0x160);
    leave();
}
