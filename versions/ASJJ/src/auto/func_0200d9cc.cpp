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
    Vec3 &operator-=(const Vec3 &b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
};

struct Obj {
    void *vt;
    Vec3 pos;
    u8 pad10[8];
    Fx32 r;
};

struct Box {
    void *vt;
    Vec3 pos;
    u8 pad10[8];
    Vec3 ext;
};

extern "C" Fx32 func_01ffc1ac(const Vec3 *v, s32 sh);

static inline Fx32 MulSh(const Fx32 &a, const Fx32 &b, s32 sh) {
    return Fx32((s32) (((s64) a.v * b.v) >> (12 + sh)));
}

extern "C" bool func_0200d9cc(Obj *a, Box *b) {
    Vec3 c(Fx32(0), Fx32(0), Fx32(0));
    Vec3 d = a->pos - b->pos;
    if (d.x < -b->ext.x) {
        c.x = -b->ext.x;
    } else if (d.x > b->ext.x) {
        c.x = b->ext.x;
    } else {
        c.x = d.x;
    }
    if (d.y < -b->ext.y) {
        c.y = -b->ext.y;
    } else if (d.y > b->ext.y) {
        c.y = b->ext.y;
    } else {
        c.y = d.y;
    }
    if (d.z < -b->ext.z) {
        c.z = -b->ext.z;
    } else if (d.z > b->ext.z) {
        c.z = b->ext.z;
    } else {
        c.z = d.z;
    }
    c -= d;
    return func_01ffc1ac(&c, 1) < MulSh(a->r, a->r, 1);
}
