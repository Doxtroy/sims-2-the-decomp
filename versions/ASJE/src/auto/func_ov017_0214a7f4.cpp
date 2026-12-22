/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5d7c(s32, s32);
s32 func_020f5d10(s32);
s32 func_020f5fdc(s32, s32);
s32 func_0204cb3c(s32, s32);
extern s16 data_0212b220[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5d7c(v, b.v));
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
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
};

static inline Fx32 Sqrt(Fx32 a) {
    return Fx32(func_020f5d10(a.v));
}
static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5fdc(y.v, x.v));
}
static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212b220[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b220[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline Fx32 Scale(Fx32 a, s64 k) {
    return Fx32((s32) (((s64) a.v * k + 0x800) >> 12));
}

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2(const Vec2 &b) {
        x = b.x;
        y = b.y;
    }
    Vec2 operator-(const Vec2 &b) const {
        Vec2 r(x - b.x, y - b.y);
        return r;
    }
    Fx32 Length() const {
        return Sqrt(x * x + y * y);
    }
};

static inline Vec2 Id(const Vec2 &v) {
    return v;
}

struct Spr {
    u8 pad0[0x50];
    Vec2 pos;
};

struct Ent {
    Spr *obj;
    Fx32 angle;
    Fx32 radius;
    Fx32 fc;
    Fx32 f10;
    Fx32 f14;
    u8 used;
    u8 f19;
    u16 id;
};

struct Obj {
    u8 pad0[0x28];
    Ent ent[10];
};

extern "C" void func_020168a4(Spr *, s32);

/* Puts an entry back on its orbit around (0x80, 0x53): polar position, then new random speeds */
extern "C" void func_ov017_0214a7f4(Obj *o, u16 i) {
    func_020168a4(o->ent[i].obj, 3);
    o->ent[i].f19 = 0;
    Vec2 pos      = Id(o->ent[i].obj->pos);
    Vec2 centre(Fx32(0x80000), Fx32(0x53000));
    const Vec2 &d    = pos - centre;
    o->ent[i].radius = d.Length();
    o->ent[i].angle  = Atan2(d.y, d.x);
    o->ent[i].angle *= Fx32(0x394bb); /* radians to degrees */
    o->ent[i].obj->pos.x = Cos(o->ent[i].angle * Fx32(0x47)) * o->ent[i].radius + Fx32(0x80000);
    o->ent[i].obj->pos.y = Sin(o->ent[i].angle * Fx32(0x47)) * o->ent[i].radius + Fx32(0x53000);
    o->ent[i].fc         = Fx32(func_0204cb3c(10, 50) << 12) / Fx32(0xa000) + Scale(Fx32(0x3c000) - o->ent[i].radius, 0xcc);
    o->ent[i].f10        = Fx32(func_0204cb3c(1, 4) << 12) / Fx32(0xa000);
}
