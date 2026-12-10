/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
extern s16 data_0212b360[];
}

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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Vec3 {
    Fx32 x;
    Fx32 y;
    Fx32 z;
};

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212b360[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b360[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

extern "C" void func_01ffc084(Vec3 *v, const Fx32 &a) {
    Fx32 s = Sin(a);
    Fx32 c = Cos(a);
    Fx32 y = v->y;
    Fx32 z = v->z;
    v->y   = y * c - z * s;
    v->z   = z * c + y * s;
}
