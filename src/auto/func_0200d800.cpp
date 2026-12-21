/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(const Vec3 &b) {
        Set(b.x, b.y, b.z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Obj {
    void *vt;
    Vec3 pos;
    u8 pad10[8];
    Fx32 r;
};

struct Cyl {
    void *vt;
    Vec3 pos;
    u8 pad10[8];
    Fx32 h;
    Fx32 r;
};

extern "C" Fx32 func_01ffc1ac(const Vec3 *v, s32 sh);

static inline Fx32 MulSh(const Fx32 &a, const Fx32 &b, s32 sh) {
    return Fx32((s32) (((s64) a.v * b.v) >> (12 + sh)));
}

extern "C" bool func_0200d800(Obj *a, Cyl *b) {
    Vec3 d = a->pos - b->pos;
    if (d.y > b->h) {
        Vec3 e = d;
        e.y -= b->h;
        Fx32 s = a->r + b->r;
        return func_01ffc1ac(&e, 1) < MulSh(s, s, 1);
    }
    if (d.y < -b->h) {
        Vec3 e = d;
        e.y += b->h;
        Fx32 s = a->r + b->r;
        return func_01ffc1ac(&e, 1) < MulSh(s, s, 1);
    }
    Fx32 s = a->r + b->r;
    return MulSh(d.x, d.x, 1) + MulSh(d.z, d.z, 1) < MulSh(s, s, 1);
}
