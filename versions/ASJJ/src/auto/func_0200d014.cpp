/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32, s32);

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
    Fx32 operator/(const Fx32 &b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3((x + b.x).v, (y + b.y).v, (z + b.z).v);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3((x - b.x).v, (y - b.y).v, (z - b.z).v);
    }
};

struct Box {
    void *vt;
    Vec3 center;
    u8 pad10[8];
    Vec3 half;
};

/* Segment a-b against an axis-aligned box: clips the 0..1 range on each axis. */
extern "C" s32 func_0200d014(const Vec3 &a, const Vec3 &b, const Box &box) {
    Vec3 min = box.center - box.half;
    Vec3 max = box.center + box.half;
    Fx32 t0, t1;
    Fx32 tmin(0);
    Fx32 tmax(0x1000);
    const Fx32 *pa   = &a.x;
    const Fx32 *pb   = &b.x;
    const Fx32 *pmin = &min.x;
    const Fx32 *pmax = &max.x;
    s32 i;
    for (i = 0; i < 3; pmin++, pmax++, pa++, pb++, i++) {
        if (*pa < *pb) {
            if (*pa > *pmax || *pb < *pmin) {
                return 0;
            }
            Fx32 d = *pb - *pa;
            t0     = *pa < *pmin ? (*pmin - *pa) / d : Fx32(0);
            t1     = *pb > *pmax ? (*pmax - *pa) / d : Fx32(0x1000);
        } else {
            if (*pb > *pmax || *pa < *pmin) {
                return 0;
            }
            Fx32 d = *pb - *pa;
            t0     = *pa > *pmax ? (*pmax - *pa) / d : Fx32(0);
            t1     = *pb < *pmin ? (*pmin - *pa) / d : Fx32(0x1000);
        }
        if (t0 > tmin) {
            tmin = t0;
        }
        if (t1 < tmax) {
            tmax = t1;
        }
        if (tmax < tmin) {
            return 0;
        }
    }
    return 1;
}
