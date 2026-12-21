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

struct M2 {
    u8 pad[0x10];
    s32 a;
    s32 p14;
    Fx32 b;
    u8 pad2[8];
};

extern "C" {
void func_01ffac40(u8 *a, u8 *b);
u8 *func_0204688c(s32 a, s32 b, s32 c);
s32 func_0204cbb4(s32 a, s32 b);
u8 *func_02014c30(u8 *a, s32 b);
void func_0201d124(void *p);
void func_02019684(void *p);
s32 func_020117e8(u8 *o, s32 a, void *p, s32 b);
void func_0202ad94(void *p);
void func_020117d8(u8 *o, s32 a, void *p, s32 b);
void func_0202123c(u8 *p);
void func_0207d100(u8 *p);
void func_0207cc64(u8 *p, s32 a);
void func_02022c90(u8 *p);
void func_02065560(u8 *p);
void func_0202283c(u8 *p);
void func_02018acc(void *p);
extern u8 *data_0213e434;

s32 func_02021724(u8 *self) {
    u8 m0[0x3c];
    u8 m1[0x18];
    M2 m2;
    u8 *t;
    s32 r;
    u16 id;

    if (self[0x40] != 0) {
        self[0x40] = 0;
    }
    func_01ffac40(*(u8 **) (self + 4) + 0xe0, self);
    t = func_0204688c(0x214, 3, 4);
    if (t != 0) {
        t = func_02014c30(t, func_0204cbb4(0x117, 0x119));
    }
    *(u16 *) (t + 0x1f8) &= ~0x40;
    *(u32 *) (t + 4) &= ~0x20000;
    func_0201d124(m0);
    func_02019684(m1);
    func_020117e8(t, 0x1e, m1, 0);
    *(s32 *) (m0 + 0x18) = 0x10;
    *(u16 *) (m0 + 0x30) = 0;
    m0[0x3a]             = 1;
    r                    = func_020117e8(t, 3, m0, 0);
    func_0202ad94(&m2);
    m2.a = *(s32 *) (self + 4);
    m2.b = Fx32(0x8000);
    func_020117d8(t, 0x45, &m2, r);
    *(u32 *) (t + 4) &= ~1;
    id = *(u16 *) (*(u8 **) (self + 4) + 0xa);
    if ((id != 0x28 || *(s32 *) (data_0213e434 + 0x47a8) == 3) && id != 1) {
        func_0202123c(self);
    } else if (id == 1) {
        func_0207d100(data_0213e434 + 0x21dc);
        func_0207cc64(data_0213e434 + 0x21dc, 0x20);
        func_02022c90(self);
    } else {
        if (*(s32 *) (data_0213e434 + 0x47a8) <= 3) {
            func_02065560(data_0213e434);
        }
        func_0202283c(self);
    }
    func_02018acc(&m2);
    func_02018acc(m1);
    func_02018acc(m0);
    return 2;
}
}
