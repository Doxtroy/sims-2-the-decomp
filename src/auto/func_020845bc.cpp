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
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(Fx32 ax, Fx32 ay, Fx32 az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Rot3 {
    Fx32 x, y, z;
    Rot3() {}
    Rot3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Rot3 &operator=(const Rot3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Rot3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Thing {
    u8 pad[0x78];
    Vec3 pos;
    Rot3 rot;
    u8 pad2[0xdc - 0x90];
    u8 dirty;
};

struct Owner {
    u8 pad[0x3c];
    void *res;
};

extern "C" {
s16 **func_02052cd0(void *res, u16 id);

void func_020845bc(Owner *o, Thing *t, s32 id) {
    s16 **p = func_02052cd0(o->res, id);
    if (p == 0) {
        return;
    }
    Vec3 pos((*p)[0] << 12, (*p)[1] << 12, (*p)[2] << 12);
    if (pos != t->pos) {
        t->pos   = pos;
        t->dirty = 1;
    }
    Fx32 a3, a4, a5;
    a5.v = (*p)[5];
    a4.v = (*p)[4];
    a3.v = (*p)[3];
    Rot3 ang(a3, a4, a5);
    Rot3 r(t->rot.x, ang.x, t->rot.z);
    if (r == t->rot) {
        return;
    }
    t->rot   = r;
    t->dirty = 1;
}
}
