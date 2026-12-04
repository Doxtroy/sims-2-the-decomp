/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5eb8(s32, s32);
extern u8 *data_0213e708;
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(const Fx32 &b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
    Vec2(Fx32 ax, Fx32 ay) :
        x(ax),
        y(ay) {}
    Vec2 operator+(const Vec2 &b) const {
        Fx32 ny = y + b.y;
        Fx32 nx = x + b.x;
        return Vec2(nx.v, ny.v);
    }
    Vec2 &operator=(Vec2 b) {
        x.v = b.x.v;
        y.v = b.y.v;
        return *this;
    }
    Vec2 &operator+=(const Vec2 &b) {
        *this = *this + b;
        return *this;
    }
};

static inline void Plot(s32 x, s32 y, u8 c) {
    u8 *p   = data_0213e708;
    s32 idx = (x >> 2) + (y << 5);
    s32 sh  = (x & 3) << 1;
    p[idx] &= ~(3 << sh);
    p[idx] |= c << sh;
}

static inline s32 Abs(s32 x) {
    return x < 0 ? -x : x;
}

static inline s32 Max(s32 a, s32 b) {
    return a > b ? a : b;
}

extern "C" void func_020ad958(s32 x0, s32 y0, s32 x1, s32 y1, u8 c) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    Vec2 step(0, 0);
    s32 n = Max(Abs(dx), Abs(dy));
    s32 i;
    if (n > 0) {
        Fx32 inv = Fx32(0x1000) / Fx32(n << 12);
        Vec2 pos;
        step.x = Fx32(dx << 12) * inv;
        step.y = Fx32(dy << 12) * inv;
        pos.x  = Fx32(x0 << 12);
        pos.y  = Fx32(y0 << 12);
        for (i = 0; i <= n; i++) {
            Plot(pos.x.v >> 12, pos.y.v >> 12, c);
            pos += step;
        }
    } else {
        Plot(x0, y0, c);
    }
}
