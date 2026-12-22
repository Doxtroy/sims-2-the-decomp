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
u8 *func_020468a0(s32 a, s32 b, s32 c);
s32 func_0204cbc0(s32 a, s32 b);
u8 *func_02014c28(u8 *a, s32 b);
void func_0201d10c(void *p);
void func_02019674(void *p);
s32 func_020117e8(u8 *o, s32 a, void *p, s32 b);
void func_0202add0(void *p);
void func_020117d8(u8 *o, s32 a, void *p, s32 b);
void func_0202128c(u8 *p);
void func_0207d010(u8 *p);
void func_0207cb54(u8 *p, s32 a);
void func_02022cd8(u8 *p);
void func_02065584(u8 *p);
void func_02022884(u8 *p);
void func_02018ac4(void *p);
extern u8 *data_0213df5c;

s32 func_0202176c(u8 *self) {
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
    t = func_020468a0(0x214, 3, 4);
    if (t != 0) {
        t = func_02014c28(t, func_0204cbc0(0x117, 0x119));
    }
    *(u16 *) (t + 0x1f8) &= ~0x40;
    *(u32 *) (t + 4) &= ~0x20000;
    func_0201d10c(m0);
    func_02019674(m1);
    func_020117e8(t, 0x1e, m1, 0);
    *(s32 *) (m0 + 0x18) = 0x10;
    *(u16 *) (m0 + 0x30) = 0;
    m0[0x3a]             = 1;
    r                    = func_020117e8(t, 3, m0, 0);
    func_0202add0(&m2);
    m2.a = *(s32 *) (self + 4);
    m2.b = Fx32(0x8000);
    func_020117d8(t, 0x45, &m2, r);
    *(u32 *) (t + 4) &= ~1;
    id = *(u16 *) (*(u8 **) (self + 4) + 0xa);
    if ((id != 0x28 || *(s32 *) (data_0213df5c + 0x47b0) == 3) && id != 1) {
        func_0202128c(self);
    } else if (id == 1) {
        func_0207d010(data_0213df5c + 0x21e4);
        func_0207cb54(data_0213df5c + 0x21e4, 0x20);
        func_02022cd8(self);
    } else {
        if (*(s32 *) (data_0213df5c + 0x47b0) <= 3) {
            func_02065584(data_0213df5c);
        }
        func_02022884(self);
    }
    func_02018ac4(&m2);
    func_02018ac4(m1);
    func_02018ac4(m0);
    return 2;
}
}
