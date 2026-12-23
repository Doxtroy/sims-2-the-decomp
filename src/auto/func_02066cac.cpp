/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 pad0[0x2a - 1];
    u16 x;
    u16 y;
};

struct Obj {
    u8 pad0[0xe8];
    Fx32 angle;
    Fx32 speed;
    s32 drag;
    Fx32 start;
    Fx32 prev;
    s32 startX;
    s32 delay;
    Fx32 accel;
};

extern "C" {
extern Touch *data_0213d95c;
void func_02067180(Fx32 *r, Fx32 *a, Fx32 b);
void func_0206716c(Fx32 *a, Fx32 b);
void func_02015354(Fx32 *r, s32 x);
void func_02067164(Fx32 *r, s32 x);
void func_02067134(Fx32 *r, Fx32 *a, Fx32 b);
s32 func_02067114(Fx32 *a, Fx32 b);
void func_02067104(Fx32 *r, Fx32 *a);
s32 func_020670e4(Fx32 *a, Fx32 b);
}

static inline bool InRect(s32 x, s32 y) {
    if (x >= 0x4d && x <= 0x6f && y >= 0x2d && y <= 0x7e) {
        return true;
    }
    return false;
}

static inline void Fling(Obj *o) {
    Fx32 diff;
    Fx32 zero;
    Fx32 r1, a1, b1;
    Fx32 r2, a2, b2;
    Fx32 n3, r3, a3, b3;
    Fx32 n4, r4, a4, b4;

    func_02067180(&diff, &o->angle, o->prev);
    func_0206716c(&o->speed, diff);
    o->delay = 0x3c;
    func_02015354(&zero, 0);
    func_0206716c(&o->accel, zero);
    func_02015354(&b1, 2);
    func_02067164(&a1, 0x800);
    func_02067134(&r1, &a1, b1);
    if (func_02067114(&o->speed, r1)) {
        func_02015354(&b2, 2);
        func_02067164(&a2, 0x800);
        func_02067134(&r2, &a2, b2);
        func_0206716c(&o->speed, r2);
    }
    func_02015354(&b3, 2);
    func_02067164(&a3, 0x800);
    func_02067134(&r3, &a3, b3);
    func_02067104(&n3, &r3);
    if (func_020670e4(&o->speed, n3)) {
        func_02015354(&b4, 2);
        func_02067164(&a4, 0x800);
        func_02067134(&r4, &a4, b4);
        func_02067104(&n4, &r4);
        func_0206716c(&o->speed, n4);
    }
}

static inline void Release(Obj *o) {
    if (o->drag == 1) {
        o->drag = 0;
        Fling(o);
    }
}

extern "C" void func_02066cac(Obj *o) {
    if (data_0213d95c->held) {
        s32 x   = data_0213d95c->x;
        s32 y   = data_0213d95c->y;
        bool in = InRect(x, y);

        if (in) {
            if (o->drag == 0) {
                o->start  = o->angle;
                o->startX = x;
            }
            o->drag  = 1;
            o->speed = Fx32(0);
            o->prev  = o->angle;
        }
        if (o->drag == 1) {
            o->angle = o->start + Fx32((x - o->startX) << 12) / Fx32(0x22000) * Fx32(0x800);
        }
        if (!in) {
            Release(o);
        }
    } else {
        Release(o);
    }
}
