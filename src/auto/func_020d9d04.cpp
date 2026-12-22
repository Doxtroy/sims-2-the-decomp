/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    s32 Get() const {
        return v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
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
    Vec3 operator+(const Vec3 &b) const {
        return Vec3((x + b.x).v, (y + b.y).v, (z + b.z).v);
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

struct Box {
    Fx32 x[2];
    Fx32 y[2];
    Fx32 z[2];
};

struct Slide {
    Vec3 o;
    s32 a;
    s32 n;
    s32 e[3][4];
};

struct Obj {
    void *vt;
    Vec3 pos;
};

struct Out {
    Vec3 pos;
    s32 a;
    s32 hit;
    Plane pl;
    Out() :
        pos(0, 0, 0) {}
};

extern "C" {
Vec3 func_020da758(const Vec3 *a, const Vec3 *n);
Slide func_020da1a4(Obj *o, const Box *box, const Vec3 &dir, void *mesh);
void func_020d9a4c(const Box *b, const Vec3 &v, Box *out);
Fx32 func_01ffc4fc(const Vec3 *a, const Vec3 *b);
void func_02085fa0(Vec3 *a, const Vec3 *b);
void func_020da00c(void *a, const void *b);
void func_01ffc54c(void *mesh, Box *b, const Vec3 &dir, Hit *hit);
Fx32 func_020da048(const Box *b, const Plane *pl);
Res func_020da808(Obj *a, const Vec3 &dir);

Out func_020d9d04(Obj *o, Box *box, const Vec3 *dir, void *mesh, const Vec3 *n, s32 minY, s32 down, Fx32 step) {
    Slide r = func_020da1a4(o, box, func_020da758(dir, n), mesh);
    if (r.a != 0) {
        Box b2;
        func_020d9a4c(box, Vec3(0, step.Get(), 0), &b2);
        if (o != NULL) {
            o->pos.y += step;
        }
        Slide r2 = func_020da1a4(o, &b2, *dir, mesh);
        if (func_01ffc4fc(&r2.o, &r2.o) > func_01ffc4fc(&r.o, &r.o)) {
            func_02085fa0(&r.o, &r2.o);
            r.a = r2.a;
            r.n = r2.n;
            func_020da00c(r.e[0], r2.e[0]);
            func_020da00c(r.e[1], r2.e[1]);
            func_020da00c(r.e[2], r2.e[2]);
            r.o.y += step;
        }
        if (o != NULL) {
            o->pos.y -= step;
        }
    }
    Out out;
    out.pos = r.o;
    out.a   = r.a;
    Box b;
    func_020d9a4c(box, r.o, &b);
    Hit hit;
    func_01ffc54c(mesh, &b, Vec3(0, -down, 0), &hit);
    if (hit.Ok()) {
        Fx32 dy = func_020da048(&b, &hit.tri->pl);
        if (func_020da808(o, r.o + Vec3(0, dy.Get(), 0)).Close() || hit.tri->pl.n.y.v < minY) {
            out.hit = 0;
            return out;
        }
        out.pos.y += dy;
        out.hit = hit.f4;
        out.pl  = hit.tri->pl;
        return out;
    }
    out.hit = 0;
    return out;
}
}
