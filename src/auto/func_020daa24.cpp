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
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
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
    Res() :
        dist(0x2000),
        f14(0) {}
    bool Close() const {
        return dist <= Fx32(0x1000);
    }
    Res &operator=(const Res &b) {
        pl   = b.pl;
        dist = b.dist;
        f14  = b.f14;
        return *this;
    }
};

struct Tri {
    u8 pad[0xc];
    Plane pl;
};

struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
    bool Ok() const {
        return dist < Fx32(0x2000);
    }
};

struct Box;

extern "C" {
Res func_020da808(s32 a, const Vec3 *dir);
void func_01ffc54c(void *a, Box *b, const Vec3 *dir, Hit *hit);

Res func_020daa24(s32 a, Box *box, const Vec3 *dir, void *mesh) {
    Res res;
    Hit hit;
    if (a != 0) {
        res = func_020da808(a, dir);
        if (res.Close()) {
            return res;
        }
    }
    func_01ffc54c(mesh, box, dir, &hit);
    if (hit.Ok()) {
        Res r;
        r.pl   = hit.tri->pl;
        r.dist = hit.dist;
        r.f14  = hit.f4;
        return r;
    }
    return res;
}
}
