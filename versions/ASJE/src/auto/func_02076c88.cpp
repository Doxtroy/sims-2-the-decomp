/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5d7c(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5d7c(v, b.v));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Sub {
    virtual void f0();
};

struct Obj {
    u8 pad[0x24];
    Sub sub;
    u8 pad2[0x4c - 0x28];
    u8 f4c;
};

struct Q {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x214 - 8];
    u8 f214[4];
    u16 flag : 1;
    u16 mode : 4;
};

struct G1 {
    u8 pad[0xf8];
    Q *q;
};

struct G2 {
    u8 pad[8];
    s32 f8;
    u8 padc[0xdac - 0xc];
    s32 *fdac;
};

struct Pair {
    Fx32 a;
    Fx32 b;
    Fx32 Ratio() const {
        return a / b;
    }
};

struct G3 {
    u8 pad[0x2164];
    Pair s;
    u8 pad2[0x21b4 - 0x216c];
    s32 id;
};

static inline u16 GetMode(Q *q) {
    return q->flag == 1 ? q->mode : 5;
}

extern "C" {
extern u32 data_027e0004;
extern G1 *data_0213e440;
extern G2 *data_02139e64;
extern G3 *data_0213e2f4;

void func_02087f6c(void *);
void func_02065954(void *);
void func_020761b8(Obj *, s32);
void func_020883f8(void *);
void func_02088598(void *, void *, s32, u16, s32);
void func_02072c88(void *, Fx32, s32);
void func_02079df8(void *);
void func_0205deb4(void *);

void func_02076c88(Obj *o) {
    Q *q;
    s32 n;
    u16 m;

    if ((data_027e0004 & 8) == 8) {
        return;
    }
    func_02087f6c(data_0213e440);
    if (data_02139e64->f8 != 0) {
        return;
    }
    func_02065954(data_0213e2f4);
    func_020761b8(o, 0);
    q = data_0213e440->q;
    if (o->f4c == 1) {
        if ((q->f4 & 0x800000) != 0x800000) {
            func_020883f8(q->f214);
        } else if (data_0213e2f4->id != -1 && data_0213e2f4->s.a > Fx32(0)) {
            if (q->flag != 1) {
                func_02088598(q->f214, q, 1, data_0213e2f4->id, 0);
            }
        } else {
            if (GetMode(q) == 1) {
                func_020883f8(q->f214);
            }
        }
        func_02072c88(&o->sub, data_0213e2f4->s.Ratio(), 0);
    }
    o->sub.f0();
    func_02079df8((u8 *) data_0213e2f4 + 0x21dc);
    if (data_02139e64->fdac != 0) {
        n = data_02139e64->fdac[1];
    } else {
        n = 50;
    }
    if (n == 12) {
        func_0205deb4((u8 *) data_0213e2f4 + 0x3030);
    }
}
}
