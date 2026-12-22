/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[4];
} T8;

extern "C" {
extern T8 data_ov003_021508b8;
extern u8 *data_0213e2f4;
extern u8 *data_02139e64;

void func_020519d8(s32, s32, s32);
s32 func_020521e0(u32);
s32 func_020512c0(s32, s32, s32, s32, s32);
void func_020515f4(s32, s32, s32, s32, s32, s32);
s32 func_ov003_0214a3cc(s32, s32, T8 *, s32, s32, s32);
void func_020165bc(u8 *, s32);
void func_ov003_0214b8c4(u8 *);
void func_0203c738(s32, s32, s32, s32, s32, s32);
void func_020480b0(u8 *, s32, s32, s32, s32);
void func_02048114(u8 *, s32, s32, s32, s32);

void func_ov003_0214b9f4(u8 *arg0) {
    s32 r5;
    s32 moved;
    s32 v;
    T8 loc;

    func_020519d8(3, 0, -1);
    if (arg0[0x13] == 0) {
        arg0[0x13] = 1;
        func_020512c0(1, 0x94, 0x8c, func_020521e0(0x7e5), 1);
    }
    if (arg0[0x14] == 1) {
        arg0[0x14] = 0;
        r5         = func_020512c0(0x32, 0x93, 0xa, func_020521e0(arg0[0x10] + 0x7ca), 1);
        func_020515f4(r5, 0x3c, 0x50, 0xaa, func_020521e0(arg0[0x10] + 0x7ce), 0);
    }
    if (arg0[0x11] == 0) {
        loc = data_ov003_021508b8;
        r5  = func_ov003_0214a3cc(*(s32 *) (arg0 + 4), 4, &loc, 0x2c, 0x34, 1);
        if (r5 != -1 && (u8) r5 != arg0[0x10]) {
            func_020165bc(*(u8 **) (*(u8 ***) (arg0 + 8) + arg0[0x10]), 0);
            arg0[0x10] = r5;
            func_020165bc(*(*(u8 ***) (arg0 + 8) + arg0[0x10]), 1);
            moved = 1;
        } else {
            moved = 0;
        }
        if (moved == 0) {
            func_ov003_0214b8c4(arg0);
            return;
        }
        func_0203c738(0, 6, 0, 0x18, 0x10, 0);
        arg0[0x14] = 1;
        return;
    }
    arg0[0x12] = arg0[0x12] - 1;
    v          = arg0[0x12];
    if (v == 0) {
        if (arg0[0x11] == 1) {
            *(u32 *) (data_0213e2f4 + 0x68) = arg0[0x10];
            func_020480b0(data_02139e64, 2, 5, 5, 8);
            func_02048114(data_02139e64, 0xc, 0, 0, 0);
            return;
        }
        func_020480b0(data_02139e64, 0x18, 0, 0, 0);
        func_02048114(data_02139e64, 0, 0, 0, 0);
        return;
    }
    if (v != 0xf) {
        return;
    }
    {
        u8 **tbl;
        tbl = *(u8 ***) (arg0 + 8);
        *(u32 *) (tbl[arg0[0x11] + 3] + 4) |= 1;
        tbl = *(u8 ***) (arg0 + 8);
        *(u32 *) (tbl[arg0[0x11] + 5] + 4) &= ~1;
    }
}
}
