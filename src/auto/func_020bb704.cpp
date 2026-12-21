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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Vec2 {
    Fx32 x, y;
};

extern "C" void func_01ffba84(void *mtx, const Vec3 *rot);

struct Obj {
    Vec3 a0;
    Vec3 c0c;
    u8 pad18[0x70 - 0x18];
    Fx32 f70;
    Vec2 s74;
    Vec3 v7c;
    Vec3 b88;
    Vec3 v94;
    u8 padA0[0xAC - 0xA0];
    Vec3 ac;
    u8 b8[0x1F8 - 0xB8];
    Vec2 s1f8;
    Fx32 f200;
    u8 pad204[4];
    s32 flags;
    void SetAc(const Vec3 &p) {
        if (!(p == ac)) {
            ac = p;
            func_01ffba84(b8, &p);
            flags = -1;
        }
    }
    void SetS(Fx32 x, Fx32 y) {
        if (s1f8.x.v != x.v || s1f8.y.v != y.v) {
            s1f8.x.v = x.v;
            s1f8.y.v = y.v;
            flags    = -1;
        }
    }
};

extern "C" {

void func_020bb704(Obj *o) {
    if (o->b88 != o->a0) {
        o->b88 = o->a0;
        o->flags |= 8;
    }
    const Vec3 &q = o->c0c;
    o->SetAc(q);
    if (o->v94 != o->v7c) {
        o->v94 = o->v7c;
        o->flags |= 8;
    }
    o->SetS(o->s74.x, o->s74.y);
    if (o->f70 != o->f200) {
        o->f200  = o->f70;
        o->flags = -1;
    }
}
}
