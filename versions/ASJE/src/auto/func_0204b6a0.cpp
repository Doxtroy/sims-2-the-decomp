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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
};

struct Obj {
    Vec3 pos;
    u8 pad[0xc];
    Fx32 r;
};

struct Node {
    Obj *data;
    Node *next;
    Obj *Data() const {
        return data;
    }
};

static inline Fx32 Abs(const Fx32 &x) {
    if (x < Fx32(0)) {
        return -x;
    }
    return x;
}

extern "C" {
Node *func_020455a4(void *);
Fx32 func_01ffc22c(const Vec3 &);

Obj *func_0204b6a0(void *arg0, Node *list, const Vec3 *pos, Node **out) {
    Node *n;
    Vec3 d(Fx32(0), Fx32(0), Fx32(0));
    if (list == 0) {
        list = func_020455a4(arg0);
    }
    if (list == 0) {
        *out = 0;
        return 0;
    }
    while (n != 0) {
        Obj *o = list->Data();
        list   = list->next;
        n      = list;
        Fx32 r = o->r;
        d.x    = Abs(o->pos.x - pos->x);
        d.y    = Abs(o->pos.y - pos->y);
        d.z    = Abs(o->pos.z - pos->z);
        if (func_01ffc22c(d) < r * r) {
            *out = list;
            return o;
        }
    }
    *out = 0;
    return 0;
}
}
