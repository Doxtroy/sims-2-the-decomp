/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
extern s16 data_0212ae60[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212ae60[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212ae60[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Vec3 &b) {
        Copy(b);
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Ctl {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    u8 pad65[0x23c - 0x65];
    Vec3 *target;
    u8 pad240[0x264 - 0x240];
    s32 state;
    s32 prev;
    Fx32 dist;
    Fx32 lookY;
    Fx32 posY;
    u8 pad278[0x2b0 - 0x278];
    Fx32 yaw;

    void SetPosDirect(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

extern "C" {
Fx32 func_01ffc270(const Vec3 &);
Fx32 func_01ffc22c(const Vec3 &);
void func_01ffc328(Vec3 *);
void func_020bb040(Ctl *);
void func_020bb454(Ctl *, const Vec3 *);
}

/* Camera state 9: moves towards the orbit point around the target (yaw in degrees, 0x47: degrees to radians), at most
   4 units per call; when it gets there, goes to state 3. Then looks at the target. */
extern "C" void func_020ba0cc(Ctl *o) {
    if (o->target == 0) {
        return;
    }
    Vec3 pos  = o->pos;
    Vec3 tgt  = *o->target;
    Vec3 a    = pos;
    a.y       = Fx32(0);
    Vec3 b    = tgt;
    b.y       = Fx32(0);
    Vec3 d    = a - b;
    Fx32 dist = func_01ffc270(d);
    pos.x     = tgt.x + Cos(o->yaw * Fx32(0x47)) * o->dist;
    pos.z     = tgt.z + Sin(o->yaw * Fx32(0x47)) * o->dist;
    pos.y     = o->posY + tgt.y;
    Vec3 d2   = o->pos - pos;
    if (func_01ffc22c(d2) > Fx32(0x4000)) {
        func_01ffc328(&d2);
        d2 *= Fx32(0x4000);
        o->SetPosDirect(o->pos - d2);
    } else {
        o->SetPos(pos);
        o->prev  = o->state;
        o->state = 3;
        func_020bb040(o);
    }
    Vec3 look = *o->target;
    look.y += o->lookY;
    func_020bb454(o, &look);
}
