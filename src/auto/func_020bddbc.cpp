/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5eb8(s32, s32);
extern s16 data_0212b360[];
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
    Fx32 operator-() const {
        return Fx32(-v);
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
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
};

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212b360[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b360[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline Fx32 Tan(const Fx32 &a) {
    return Sin(a) / Cos(a);
}

struct Mtx44 {
    Fx32 m[4][4];
};

struct Cam {
    u8 pad0[0xb0];
    Mtx44 proj;
    u8 padf0[0x170 - 0xf0];
    Fx32 nearZ;
    Fx32 farZ;
    Fx32 fovy;
    Fx32 fovx;
    u32 flags;
    u8 pad184[0x194 - 0x184];
    Fx32 w;
    Fx32 h;
    u8 pad19c[0x1ac - 0x19c];
    u8 ortho;
};

extern "C" {
void func_020bdbe0(Cam *);
void func_020fcdb0(Mtx44 *);

void func_020bddbc(Cam *o) {
    if (((o->flags << 29) >> 31) == 0) {
        return;
    }
    if (o->ortho == 0) {
        o->flags &= ~4;
        func_020bdbe0(o);
        func_020fcdb0(&o->proj);
        Fx32 sx         = Fx32(0x1000) / Tan(o->fovy / Fx32(0x2000));
        Fx32 sy         = Fx32(0x1000) / Tan(o->fovx / Fx32(0x2000));
        Fx32 q          = o->farZ / (o->farZ - o->nearZ);
        o->proj.m[0][0] = sx;
        o->proj.m[1][1] = sy;
        o->proj.m[2][2] = -q;
        o->proj.m[3][2] = -q * o->nearZ;
        o->proj.m[2][3] = -Fx32(0x1000);
    } else {
        o->proj.m[0][0] = -(Fx32(0x2000) / o->w);
        o->proj.m[1][1] = Fx32(0x2000) / o->h;
        o->proj.m[2][2] = Fx32(0x2000) / (o->farZ - o->nearZ);
        o->proj.m[3][2] = -((o->farZ + o->nearZ) / (o->farZ - o->nearZ));
        o->proj.m[3][3] = Fx32(0x1000);
    }
}
}
