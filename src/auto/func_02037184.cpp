/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct MsgH {
    u8 base[0x10];
    Fx32 a;
    s32 b;
};

extern "C" {
void func_0201d124(void *);
void func_0201d56c(void *);
void func_0201d844(void *);
void func_020276c8(void *);
void func_02028c84(void *);
void func_0202873c(void *);
void func_020117e8(void *, s32, void *, void *);
s32 func_0200e1ac(void *, s32);
void func_0203734c(u8 *);
void func_02018acc(void *);
extern u8 *data_0213e580;
extern u8 *data_0213e434;

void func_02037184(u8 *arg0) {
    u8 f[0xd8];

    func_0201d124(f + 0x0);
    func_0201d56c(f + 0x3c);
    func_0201d844(f + 0x60);
    func_020276c8(f + 0x78);
    func_02028c84(f + 0x94);
    func_0202873c(f + 0xb0);
    func_020117e8(*(void **) (arg0 + 4), 0x34, f + 0x94, 0);
    *(u16 *) (f + 0x8c) = 0x4b;
    *(s32 *) (f + 0x88) = *(s32 *) (arg0 + 4);
    *(s32 *) (f + 0x90) = *(s32 *) (arg0 + 0x2c);
    func_020117e8(*(void **) (arg0 + 4), 0x21, f + 0x78, 0);
    *(u16 *) (f + 0x30) = 0x69;
    *(s32 *) (f + 0x10) = func_0200e1ac(*(void **) (data_0213e580 + 0xf8), 5);
    *(s32 *) (f + 0x14) = 0x3c;
    func_020117e8(*(void **) (arg0 + 4), 3, f + 0x0, 0);
    *(u8 *) (f + 0x70)  = 0;
    *(u16 *) (f + 0x72) = 0xc8;
    func_020117e8(*(void **) (arg0 + 4), 0x23, f + 0x60, 0);
    *(u16 *) (f + 0x4c) = 0x11e;
    *(u16 *) (f + 0x58) = 0x86;
    func_020117e8(*(void **) (arg0 + 4), 0x22, f + 0x3c, 0);
    *(u16 *) (f + 0xc0) = 0x1d;
    func_020117e8(*(void **) (arg0 + 4), 0x2d, f + 0xb0, 0);
    *(u16 *) (f + 0xc2) = 0x254;
    func_020117e8(*(void **) (arg0 + 4), 0x2d, f + 0xb0, 0);
    ((MsgH *) (f + 0x94))->b = 9;
    ((MsgH *) (f + 0x94))->a = Fx32(0x88);
    func_020117e8(*(void **) (arg0 + 4), 0x34, f + 0x94, 0);
    func_0203734c(arg0);
    *(s32 *) (data_0213e434 + 0x3c) = *(s32 *) (data_0213e434 + 0x480c) + 0x3c;
    func_02018acc(f + 0xb0);
    func_02018acc(f + 0x94);
    func_02018acc(f + 0x78);
    func_02018acc(f + 0x60);
    func_02018acc(f + 0x3c);
    func_02018acc(f + 0x0);
}
}
