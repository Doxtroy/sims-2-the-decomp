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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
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
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 &operator-=(const Vec3 &b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
};

struct Plane {
    Vec3 n;
    Fx32 d;
    Plane() :
        n(0, 0, 0) {}
};

struct Res {
    Plane pl;
    Fx32 dist;
    s32 f14;
    Res() :
        dist(0x2000),
        f14(0) {}
};

struct Obj {
    virtual s32 Hit(Obj *o);
    virtual Vec3 Normal(Obj *o);
    Vec3 pos;
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x1c];
    u8 f24[1];
};

extern "C" {
extern s32 data_027e0000;
extern u8 data_0213927c[];
extern s32 data_02139280[];
extern Ent *data_021392fc[][32];
Obj *func_0200b8ac(void *);
Fx32 func_01ffc4fc(const Vec3 *a, const Vec3 *b);

Res func_020da808(Obj *a, const Vec3 *dir) {
    Res res;
    s32 i;

    if (a == NULL) {
        return res;
    }
    if (data_0213927c[data_027e0000] == 0) {
        return res;
    }
    a->pos += *dir;
    for (i = data_02139280[data_027e0000] - 1; i >= 0; i--) {
        Ent *e = data_021392fc[data_027e0000][i];
        Obj *o = func_0200b8ac(e->f24);
        if (o != NULL && o != a && (e->flags & 0x100) != 0x100 && a->Hit(o)) {
            a->pos -= *dir;
            res.pl.n = a->Normal(o);
            if (func_01ffc4fc(dir, &res.pl.n) < Fx32(0)) {
                res.dist = Fx32(0);
            }
            return res;
        }
    }
    a->pos -= *dir;
    return res;
}
}
