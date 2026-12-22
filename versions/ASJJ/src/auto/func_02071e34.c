/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

extern u16 data_0211f4f0[];
void func_0203d23c(s32, S16);
void func_0203cc3c(s32, s32);
void func_0203ded0(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
void func_0203c624(s32, s32, s32, s32, s32, s32, s32);
void func_02051b54(s32, s32, s32);
void func_02051dbc(S16);
void func_02051b30(s32);
s32 func_020524a8(s32);
void func_02050acc(s32, s32);
void func_0205161c(s32, s32, s32, s32, s32, s32);
void func_0203c368(s32, s32);
void func_0203c2f8(s32, s32);
void func_0203c5c0(s32, s32, s32, s32);

void func_02071e34(u8 *arg0, s32 arg1, s32 arg2) {
    S16 h;
    A16 a;
    B8 b;
    u8 *pb;
    u16 *pa;

    if (arg0[0x1C] != 0) {
        return;
    }
    h.v = data_0211f4f0[0];
    func_0203d23c(1, h);
    func_0203cc3c(1, 0x30);
    pb    = (u8 *) &b;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &a;
    pa[0] = 0;
    pa[1] = 0;
    func_0203ded0(h, 0x1A70, 0xF3, 0, 0xE0, 0, 0x10, a, b, 0x102);
    func_0203c624(1, 0xF3, 0xE, 0, 0, 0x12, 8);
    func_02051b54(3, 0, -1);
    func_02051dbc(h);
    func_02051b30(0xC);
    func_02050acc(func_020524a8(arg2), 0);
    func_0205161c(0xFC, 8, 8, 0x80, func_020524a8(arg1), 0);
    func_0203c368(1, -0x380000);
    func_0203c2f8(1, 0x400000);
    func_0203c5c0(1, -0x380000, 0, 0x3C);
    *(u16 *) (arg0 + 0x1A) = 0x78;
    arg0[0x1C]             = 1;
}
