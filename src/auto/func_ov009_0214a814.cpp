/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(const Fx32 &b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
};

struct Obj {
    u8 pad[0x20];
    Fx32 f20;
    Fx32 f24;
};

extern "C" {
extern Fx32 data_0213e6f4;

void func_ov009_0214a814(Obj *o, Fx32 t, s32 flag) {
    Fx32 r = (Fx32(0x6486) - Fx32(0x3243)) * t / data_0213e6f4 + Fx32(0x3243);
    o->f24 = r;
    if (flag == 0) {
        o->f20 = r;
    }
}
}
