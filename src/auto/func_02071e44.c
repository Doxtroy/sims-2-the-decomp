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

extern u16 data_0211f9c4[];
void func_0203d208(s32, S16);
void func_0203cc08(s32, s32);
void func_0203de9c(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
void func_0203c5f0(s32, s32, s32, s32, s32, s32, s32);
void func_02051a50(s32, s32, s32);
void func_02051b80(S16);
void func_02051a2c(s32);
s32 func_02052258(s32);
void func_02050af0(s32, s32);
void func_0205166c(s32, s32, s32, s32, s32, s32);
void func_0203c334(s32, s32);
void func_0203c2c4(s32, s32);
void func_0203c58c(s32, s32, s32, s32);

void func_02071e44(u8 *arg0, s32 arg1, s32 arg2) {
    S16 h;
    A16 a;
    B8 b;
    u8 *pb;
    u16 *pa;

    if (arg0[0x1C] != 0) {
        return;
    }
    h.v = data_0211f9c4[0];
    func_0203d208(1, h);
    func_0203cc08(1, 0x30);
    pb    = (u8 *) &b;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &a;
    pa[0] = 0;
    pa[1] = 0;
    func_0203de9c(h, 0x1A70, 0xF3, 0, 0xE0, 0, 0x10, a, b, 0x102);
    func_0203c5f0(1, 0xF3, 0xE, 0, 0, 0x12, 8);
    func_02051a50(3, 0, -1);
    func_02051b80(h);
    func_02051a2c(0xC);
    func_02050af0(func_02052258(arg2), 0);
    func_0205166c(0xFC, 8, 8, 0x80, func_02052258(arg1), 0);
    func_0203c334(1, -0x380000);
    func_0203c2c4(1, 0x400000);
    func_0203c58c(1, -0x380000, 0, 0x3C);
    *(u16 *) (arg0 + 0x1A) = 0x78;
    arg0[0x1C]             = 1;
}
