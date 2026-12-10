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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(s32 b) const {
        return Fx32((s32) (((s64) v * b + 0x800) >> 12));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Vec3 &b) {
        Set(b.x, b.y, b.z);
    }
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 operator*(s32 s) const {
        return Vec3(x * s, y * s, z * s);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Msg {
    u8 pad0[0x1c];
    void *obj;
    u8 pad1[0x30 - 0x20];
    u16 f30;
    u8 pad2[0x35 - 0x32];
    u8 f35;
    u8 pad3[0x3c - 0x36];
};

struct Obj {
    u8 pad0[0x10];
    Vec3 f10;
    u8 pad1[0x78 - 0x1c];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
    u8 pad3[0x128 - 0xdd];
    u8 f128;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct A {
    u8 pad0[4];
    Obj *obj;
};

extern "C" {
void *func_0201d124(Msg *);
void func_020117e8(Obj *, s32, Msg *, A *);
void func_02018af8(void *, s32, Obj *, s32);
void func_01ffc328(Vec3 *);
void func_02018acc(Msg *);
extern Vec3 data_027e1148;

s32 func_02033e64(A *a, Obj *b) {
    Msg m;
    func_0201d124(&m);
    m.f30 = 0x40;
    m.obj = b;
    m.f35 = 1;
    func_020117e8(a->obj, 3, &m, a);
    func_02018af8(&b->f128, 2, a->obj, 2);
    a->obj->f10 = data_027e1148;
    Vec3 d      = a->obj->GetPos() - b->GetPos();
    Vec3 n(d);
    n.y = Fx32(0);
    func_01ffc328(&n);
    Vec3 t  = n * 0x8000;
    n       = t;
    Vec3 np = n + b->GetPos();
    a->obj->SetPos(np);
    func_02018acc(&m);
    return 2;
}
}
