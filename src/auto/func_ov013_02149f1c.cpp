/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5eb8(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Obj {
    u8 pad0[0x80];
    Fx32 x;
    Fx32 y;
    u8 pad88[8];
    Fx32 px;
    Fx32 py;
};

extern "C" void func_ov013_02149d70(Obj *, s32, s32);

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
}

extern "C" void func_ov013_02149f1c(Obj *o) {
    Fx32 dx = o->x - o->px;
    Fx32 dy = o->y - o->py;
    Fx32 n  = Abs(dx);
    if (Abs(dy) > n) {
        n = Abs(dy);
    }
    if (n > Fx32(0)) {
        s32 i;
        s32 sx  = (dx / n).v;
        s32 sy  = (dy / n).v;
        s32 x   = o->x.v;
        s32 y   = o->y.v;
        s32 cnt = n.v >> 12;
        for (i = 0; i <= cnt; i++) {
            func_ov013_02149d70(o, (x + 0x800) >> 12, (y + 0x800) >> 12);
            x += sx;
            y += sy;
        }
    } else {
        func_ov013_02149d70(o, o->x.v >> 12, o->y.v >> 12);
    }
}
