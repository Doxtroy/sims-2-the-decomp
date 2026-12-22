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

extern u16 data_0211f888[];
void func_0203d190(s32, S16);
void func_0203cb90(s32, s32);
void func_0203de24(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
void func_0203c578(s32, s32, s32, s32, s32, s32, s32);
void func_020519d8(s32, s32, s32);
void func_02051b08(S16);
void func_020519b4(s32);
s32 func_020521e0(s32);
void func_02050a78(s32, s32);
void func_020515f4(s32, s32, s32, s32, s32, s32);
void func_0203c2bc(s32, s32);
void func_0203c24c(s32, s32);
void func_0203c514(s32, s32, s32, s32);

void func_02071dcc(u8 *arg0, s32 arg1, s32 arg2) {
    S16 h;
    A16 a;
    B8 b;
    u8 *pb;
    u16 *pa;

    if (arg0[0x1C] != 0) {
        return;
    }
    h.v = data_0211f888[0];
    func_0203d190(1, h);
    func_0203cb90(1, 0x30);
    pb    = (u8 *) &b;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &a;
    pa[0] = 0;
    pa[1] = 0;
    func_0203de24(h, 0x1A70, 0xF3, 0, 0xE0, 0, 0x10, a, b, 0x102);
    func_0203c578(1, 0xF3, 0xE, 0, 0, 0x12, 8);
    func_020519d8(3, 0, -1);
    func_02051b08(h);
    func_020519b4(0xC);
    func_02050a78(func_020521e0(arg2), 0);
    func_020515f4(0xFC, 8, 8, 0x80, func_020521e0(arg1), 0);
    func_0203c2bc(1, -0x380000);
    func_0203c24c(1, 0x400000);
    func_0203c514(1, -0x380000, 0, 0x3C);
    *(u16 *) (arg0 + 0x1A) = 0x78;
    arg0[0x1C]             = 1;
}
