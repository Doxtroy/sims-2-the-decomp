/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32 num, s32 den);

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
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Range {
    Fx32 min;
    Fx32 max;
    const Fx32 &Min() const {
        return min;
    }
    const Fx32 &Max() const {
        return max;
    }
    Fx32 Ratio(Fx32 x) const {
        return (x - Min()) / (Max() - Min());
    }
    Fx32 Lerp(const Fx32 &t) const {
        return t * (Max() - Min()) + Min();
    }
};

struct Slider {
    u8 pad0[0x50];
    Fx32 x; /* 0x50 */
    Fx32 y; /* 0x54 */
    u8 pad58[0x28];
    Fx32 touchX; /* 0x80 */
    Fx32 touchY; /* 0x84 */
    u8 pad88[8];
    Fx32 ratio;   /* 0x90 */
    Range rangeX; /* 0x94 */
    Range rangeY; /* 0x9c */
    Fx32 grab;    /* 0xa4 */
    u8 flags;     /* 0xa8 */
    void UpdateRatio(Fx32 p) {
        if (flags & 1) {
            ratio = (p - rangeY.Min()) / (rangeY.Max() - rangeY.Min());
        } else {
            ratio = (p - rangeX.Min()) / (rangeX.Max() - rangeX.Min());
        }
    }
};

extern "C" void func_02017ae0(Slider *o) {
    if (o->flags & 1) {
        Fx32 y = o->touchY + o->grab;
        if (y > o->rangeY.Max()) {
            y = o->rangeY.Max();
        } else if (y < o->rangeY.Min()) {
            y = o->rangeY.Min();
        }
        o->y = y;
        o->UpdateRatio(y);
        if (o->flags & 2) {
            o->x = o->rangeX.Lerp(o->ratio) + Fx32(0x800);
        }
    } else {
        Fx32 x = o->touchX + o->grab;
        if (x > o->rangeX.Max()) {
            x = o->rangeX.Max();
        } else if (x < o->rangeX.Min()) {
            x = o->rangeX.Min();
        }
        o->x = x;
        o->UpdateRatio(x);
        if (o->flags & 2) {
            o->y = o->rangeY.Lerp(o->ratio) + Fx32(0x800);
        }
    }
}
