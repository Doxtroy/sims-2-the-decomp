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
void func_0201d10c(void *);
void func_0201d554(void *);
void func_0201d82c(void *);
void func_02027708(void *);
void func_02028cbc(void *);
void func_02028774(void *);
void func_020117e8(void *, s32, void *, void *);
s32 func_0200e1ac(void *, s32);
void func_02037380(u8 *);
void func_02018ac4(void *);
extern u8 *data_0213e0a8;
extern u8 *data_0213df5c;

void func_020371b8(u8 *arg0) {
    u8 f[0xd8];

    func_0201d10c(f + 0x0);
    func_0201d554(f + 0x3c);
    func_0201d82c(f + 0x60);
    func_02027708(f + 0x78);
    func_02028cbc(f + 0x94);
    func_02028774(f + 0xb0);
    func_020117e8(*(void **) (arg0 + 4), 0x34, f + 0x94, 0);
    *(u16 *) (f + 0x8c) = 0x4b;
    *(s32 *) (f + 0x88) = *(s32 *) (arg0 + 4);
    *(s32 *) (f + 0x90) = *(s32 *) (arg0 + 0x2c);
    func_020117e8(*(void **) (arg0 + 4), 0x21, f + 0x78, 0);
    *(u16 *) (f + 0x30) = 0x69;
    *(s32 *) (f + 0x10) = func_0200e1ac(*(void **) (data_0213e0a8 + 0xf8), 5);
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
    func_02037380(arg0);
    *(s32 *) (data_0213df5c + 0x3c) = *(s32 *) (data_0213df5c + 0x4814) + 0x3c;
    func_02018ac4(f + 0xb0);
    func_02018ac4(f + 0x94);
    func_02018ac4(f + 0x78);
    func_02018ac4(f + 0x60);
    func_02018ac4(f + 0x3c);
    func_02018ac4(f + 0x0);
}
}
