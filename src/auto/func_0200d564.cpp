/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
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

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Obj {
    void *vt;
    Vec3 pos;
    u8 pad10[8];
    Fx32 hx;
    Fx32 hy;
    Fx32 hz;
};

static inline Fx32 MulSh(Fx32 a, Fx32 b, s32 sh) {
    return Fx32((s32) (((s64) a.v * b.v) >> (12 + sh)));
}

extern "C" bool func_0200d564(Obj *a, Obj *b) {
    Vec3 d = b->pos - a->pos;
    Fx32 cx;
    Fx32 cz;
    if (!(d.y - b->hx < a->hy) || !(d.y + b->hx > -a->hy)) {
        return false;
    }
    {
        if (d.x < -a->hx) {
            cx = -a->hx;
        } else if (d.x > a->hx) {
            cx = a->hx;
        } else {
            cx = d.x;
        }
        if (d.z < -a->hz) {
            cz = -a->hz;
        } else if (d.z > a->hz) {
            cz = a->hz;
        } else {
            cz = d.z;
        }
        Fx32 ex = cx - d.x;
        Fx32 ez = cz - d.z;
        s32 r   = b->hy.v;
        return MulSh(ex, ex, 1) + MulSh(ez, ez, 1) < Fx32((s32) (((s64) r * r) >> 13));
    }
}
