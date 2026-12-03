/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
extern s16 data_0212b360[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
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

struct Elem {
    u8 pad[0x14];
    u32 flags;
    Vec2 a;
    Vec2 b;
    Fx32 c;
    u8 pad2[0x5c - 0x2c];
    Vec2 ang;
    Vec2 spd;
    Vec2 amp;
};

struct Slot {
    u8 hdr[8];
    Elem e[4];
};

extern "C" {
extern s32 data_027e0000;
extern Slot data_02139438[];
}

extern "C" void func_0203ba60(s32 i) {
    Elem *e = &data_02139438[data_027e0000].e[i];
    if (e->spd.x != Fx32(0)) {
        e->ang.x += e->spd.x;
        e->a.x += Cos(e->ang.x) * e->amp.x;
    }
    if (e->spd.y != Fx32(0)) {
        e->ang.y += e->spd.y;
        e->a.y += Sin(e->ang.y) * e->amp.y;
    }
}
