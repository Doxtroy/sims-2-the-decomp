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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator*(const Fx32 &s) const {
        return Vec3((x * s).v, (y * s).v, (z * s).v);
    }
};

struct Plane {
    Vec3 n;
    Fx32 d;
    Plane() :
        n(0, 0, 0) {}
    Plane &operator=(const Plane &b) {
        n = b.n;
        d = b.d;
        return *this;
    }
};

struct Res {
    Plane pl;
    Fx32 dist;
    s32 f14;
    bool Close() const {
        return dist <= Fx32(0x1000);
    }
};

struct Slide {
    Vec3 o;
    s32 a;
    s32 n;
    Plane e[3];
    Slide() :
        o(0, 0, 0) {}
};

struct Obj;
struct Box;

extern "C" {
Res func_020da510(Obj *o, const Box *box, const Vec3 &dir, void *mesh);
Vec3 func_020da244(const Vec3 &a, const Vec3 &n);
Fx32 func_01ffc4fc(const Vec3 &a, const Vec3 &b);
Vec3 func_01ffc2ec(const Vec3 &v);
Fx32 func_02067148(const Fx32 &a, Fx32 b);
Fx32 func_02067194(const Fx32 &a, Fx32 b);
void func_02015330(Vec3 *r, const Fx32 &x, const Fx32 &y, const Fx32 &z);
}

/* The nesting depth of these inlines decides where the temporaries of the cross product live on the stack. */
static inline Vec3 CrossXYZ(const Vec3 &a, const Vec3 &b) {
    Vec3 r;
    func_02015330(&r, func_02067194(func_02067148(a.y, b.z), func_02067148(a.z, b.y)),
                  func_02067194(func_02067148(a.z, b.x), func_02067148(a.x, b.z)),
                  func_02067194(func_02067148(a.x, b.y), func_02067148(a.y, b.x)));
    return r;
}

static inline Vec3 Cross(const Vec3 &a, const Vec3 &b) {
    return CrossXYZ(a, b);
}

static inline Vec3 operator%(const Vec3 &a, const Vec3 &b) {
    return Cross(a, b);
}

static inline Vec3 Crease(const Plane &a, const Plane &b) {
    return a.n % b.n;
}

extern "C" {
/* Moves by dir against the world: slides along the first contact plane, then along the second one or along the
   crease between both. Returns the allowed movement and the contact planes. */
Slide func_020d9c90(Obj *o, const Box *box, const Vec3 &dir, void *mesh) {
    Slide s;
    Res r1 = func_020da510(o, box, dir, mesh);
    s.a    = r1.f14;
    if (!r1.Close()) {
        s.o = dir;
        s.n = 0;
        return s;
    }
    Vec3 d1 = func_020da244(dir, r1.pl.n);
    Res r2  = func_020da510(o, box, d1, mesh);
    if (!r2.Close()) {
        s.o    = d1;
        s.n    = 1;
        s.e[0] = r1.pl;
        return s;
    }
    if (s.a == 0) {
        s.a = r2.f14;
    }
    Vec3 d2 = func_020da244(dir, r2.pl.n);
    if (func_01ffc4fc(d2, r1.pl.n) >= Fx32(0)) {
        Res r3 = func_020da510(o, box, d2, mesh);
        if (r3.Close()) {
            s.o = Vec3(0, 0, 0);
            if (s.a == 0) {
                s.a = r3.f14;
            }
            s.n    = 3;
            s.e[0] = r1.pl;
            s.e[1] = r2.pl;
            s.e[2] = r3.pl;
            return s;
        }
        s.o    = d2;
        s.n    = 1;
        s.e[0] = r2.pl;
        return s;
    }
    Vec3 c  = func_01ffc2ec(Crease(r1.pl, r2.pl));
    Vec3 d3 = c * func_01ffc4fc(c, dir);
    Res r4  = func_020da510(o, box, d3, mesh);
    s.e[0]  = r1.pl;
    s.e[1]  = r2.pl;
    if (r4.Close()) {
        s.o = Vec3(0, 0, 0);
        if (s.a == 0) {
            s.a = r4.f14;
        }
        s.n    = 3;
        s.e[2] = r4.pl;
        return s;
    }
    s.o = d3;
    s.n = 2;
    return s;
}
}
