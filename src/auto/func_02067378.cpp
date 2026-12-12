/* compiler: 1.2/sp2p3 -pragma "inline_max_size(10000)" */
#include "m2c.h"

struct H4 {
    u16 a, b;
};
struct B4 {
    u8 a, b, c, d;
};
struct U16One {
    u16 v;
};

extern "C" {
extern s32 data_027e0000;
s32 func_020f5eb8(s32, s32);
void func_0203cc08(s32 a, s32 b);
void func_0203cd00(U16One *p);
void func_0203de9c(U16One a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, H4 h, B4 i, s32 j);
void func_0203e23c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 e2, H4 f, B4 g, s32 h);
void func_0203de20(s32 a, s32 b, s32 c, s32 d);
void func_0203c334(s32 a, s32 b);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Obj {
    u8 pad0[0xc0];
    U16One bg[2];
    s32 state;
    s32 count;
    s32 dur;
    u16 d0;
    u16 d2;
    s32 d4;
    u8 pad1[0xe4 - 0xd8];
    u8 e4;
    u8 pad2[3];
    Fx32 e8;
    Fx32 ec;
    s32 f0;
    u8 pad3[0x108 - 0xf4];
    u8 x108;
};

static inline void Load1(U16One *bg, s32 k) {
    H4 h1;
    B4 b1;
    u8 *q;
    u16 *w;

    q    = (u8 *) &b1;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    w    = (u16 *) &h1;
    w[0] = 0;
    w[1] = 0;
    func_0203de9c(*bg, 0x1a5a, k, 0, 0, 0, 0, h1, b1, 5);
}

static inline void Load2(Obj *o) {
    H4 h2;
    B4 b2;
    u8 *q;
    u16 *w;

    q    = (u8 *) &b2;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    w    = (u16 *) &h2;
    w[0] = 0;
    w[1] = 0;
    func_0203e23c(3, o->d0, 1, 0x50, 0x50, 0xb0, h2, b2, 0);
}

static inline void Setup(Obj *o) {
    U16One *bg;
    s32 k;

    func_0203cc08(3, 1);
    o->x108 = 0;
    if (o->d0 == 0xffff) {
        o->e8   = Fx32(0);
        o->ec   = Fx32(0x80);
        k       = 1;
        o->x108 = 1;
        o->f0   = 0;
        if (o->e4 == 0) {
            bg = &o->bg[1];
            k  = 0x79;
        } else {
            bg = &o->bg[0];
        }
        func_0203cd00(bg);
        Load1(bg, k);
        o->d0 = 0x1a5a;
        o->d2 = 0x1a5a;
    }
    func_0203cc08(3, 0);
    Load2(o);
    func_0203de20((s32) ((u8 *) 0x5000000 + (data_027e0000 << 10)) + 0xa0, o->d2, 0x50, 0xb0);
}

static inline void Enter(Obj *o) {
    Setup(o);
}

extern "C" void func_02067378(Obj *o) {
    if (o->state == 0) {
        return;
    }
    if (o->state == 2) {
        return;
    }
    Fx32 t(0x1000);
    Fx32 off(0);
    if (o->dur != 0) {
        o->count++;
        t = Fx32(o->count << 12) / Fx32(o->dur << 12);
    }
    switch (o->state) {
        case 1:
            off = (Fx32(0x1000) - t) * Fx32(0x50000);
            if (o->count >= o->dur) {
                o->dur   = 0;
                o->state = 2;
            }
            break;
        case 3:
            off = -t * Fx32(0x50000);
            if (o->count > o->dur) {
                o->count = 0;
                o->dur   = 4;
                o->state = 1;
                Enter(o);
            }
            break;
    }
    func_0203c334(3, -((o->d4 << 16) + (off.v << 4)));
}
