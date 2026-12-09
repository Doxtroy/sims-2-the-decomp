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
    bool operator!=(Fx32 b) const {
        return v != b.v;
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
    Vec3 &operator+=(const Vec3 &b) {
        x.v += b.x.v;
        y += b.y;
        z += b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Obj {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    u8 pad65[0x2a8 - 0x65];
    u16 count;
    u8 pad2aa[0x2ba - 0x2aa];
    u8 active;
    u8 b2bb;
    u8 b2bc;
    u8 pad2bd[3];
    s32 handle;
};

extern "C" {
extern u8 *data_0213e580;
s32 func_0204c9c4(s32 n);
void func_0208485c(s32 a, s32 b);
void func_02084874(s32 a, s32 b);
void func_020d5604(s32 h);

void func_020b9cf4(Obj *o) {
    if (o->active == 0) {
        return;
    }
    if (o->count != 0) {
        Vec3 p;
        p = o->pos;
        Vec3 d(func_0204c9c4(0x7fff), func_0204c9c4(0x7fff), func_0204c9c4(0x7fff));
        p.x.v += d.x.v;
        p.y += d.y;
        p.z += d.z;
        if (p != o->pos) {
            o->pos   = p;
            o->dirty = 1;
        }
        o->count--;
    }
    if (o->count == 0) {
        o->active = 0;
        func_0208485c(*(s32 *) (data_0213e580 + 0xfc), o->b2bc);
        func_02084874(*(s32 *) (data_0213e580 + 0xfc), o->b2bb);
        func_020d5604(o->handle);
        o->handle = -1;
    }
}
}
