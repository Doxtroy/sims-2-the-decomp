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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(Vec3 &b) {
        *this = b;
    }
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
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
};

struct Obj {
    u8 pad0[0x68];
    Vec3 *tgt;
    u8 pad1[0x23c - 0x6c];
    Vec3 *last;
    u8 pad2[0x270 - 0x240];
    Fx32 h;
    u8 pad3[0x298 - 0x274];
    Vec3 pos;
    Fx32 speed;
    u8 pad4[0x2b8 - 0x2a8];
    u8 moving;
    u8 pad5[2];
    u8 snd;
};

struct G {
    u8 pad[0xfc];
    void *xfc;
};

extern "C" {
extern G *data_0213e580;
Fx32 func_01ffc22c(const Vec3 &v);
void func_01ffc328(Vec3 *v);
void func_020bb920(Obj *o, const Vec3 *p);
void func_02084874(void *a, u8 b);

void func_020b9edc(Obj *o) {
    Vec3 tgt(*o->tgt);
    tgt.y += o->h;
    Vec3 d = o->pos - tgt;
    if (o->moving) {
        if (!(func_01ffc22c(d) < o->speed * o->speed)) {
            func_01ffc328(&d);
            d *= o->speed;
            o->pos -= d;
            func_020bb920(o, &o->pos);
        } else {
            o->pos = tgt;
            func_020bb920(o, &o->pos);
            o->moving = 0;
            o->last   = o->tgt;
            func_02084874(data_0213e580->xfc, o->snd);
        }
    } else {
        func_020bb920(o, &tgt);
    }
}
}
