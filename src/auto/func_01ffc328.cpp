/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    bool IsZero() const {
        return x == Fx32(0) && y == Fx32(0) && z == Fx32(0);
    }
};

extern "C" void func_01ffc328(Vec3 *v) {
    s64 t;
    s32 sq;
    s64 r;

    if (v->IsZero()) {
        v->x = v->y = v->z = Fx32(0);
        return;
    }
    t = (s64) v->x.v * v->x.v;
    t += (s64) v->y.v * v->y.v;
    t += (s64) v->z.v * v->z.v;
    *(volatile u16 *) 0x04000280 = 2;
    *(volatile s64 *) 0x04000290 = 0x0100000000000000LL;
    *(volatile s64 *) 0x04000298 = t;
    *(volatile u16 *) 0x040002B0 = 1;
    *(volatile u64 *) 0x040002B8 = (u64) (t << 2);
    while (*(volatile u16 *) 0x040002B0 & 0x8000) {
    }
    sq = *(volatile s32 *) 0x040002B4;
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
    r      = *(volatile s64 *) 0x040002A0;
    r      = r * sq;
    v->x.v = (s32) ((r * v->x.v + 0x100000000000LL) >> 45);
    v->y.v = (s32) ((r * v->y.v + 0x100000000000LL) >> 45);
    v->z.v = (s32) ((r * v->z.v + 0x100000000000LL) >> 45);
}
