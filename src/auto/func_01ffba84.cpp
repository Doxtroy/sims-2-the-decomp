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
    Fx32 operator-() const {
        return Fx32(-v);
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

struct Mtx {
    s32 m[4][4];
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

static inline void SinCos(Fx32 a, Fx32 &s, Fx32 &c) {
    s = Sin(a);
    c = Cos(a);
}

extern "C" void func_01ffba84(Mtx *m, const Vec3 *r) {
    Fx32 sx, cx, sy, cy, sz, cz, sxsz, sxcz;
    SinCos(r->x, sx, cx);
    SinCos(r->y, sy, cy);
    SinCos(r->z, sz, cz);
    sxsz       = sx * sz;
    sxcz       = sx * cz;
    m->m[0][0] = (cy * cz + sy * sxsz).v;
    m->m[0][1] = (cx * sz).v;
    m->m[0][2] = (cy * sxsz - sy * cz).v;
    m->m[1][0] = (sy * sxcz - sz * cy).v;
    m->m[1][1] = (cx * cz).v;
    m->m[1][2] = (sy * sz + sxcz * cy).v;
    m->m[2][0] = (cx * sy).v;
    m->m[2][1] = (-sx).v;
    m->m[2][2] = (cx * cy).v;
}
