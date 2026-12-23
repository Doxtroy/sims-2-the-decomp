/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5d7c(s32, s32);
extern const u8 data_02125a68[][2];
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
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5d7c(v, b.v));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 a, s32 b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Fx32 Dot(const Vec2 &b) const {
        return x * b.x + y * b.y;
    }
};

struct Ball {
    Vec2 pos;
    Vec2 vel;
    Fx32 radius;
    u8 kind;
};

struct Hit {
    Fx32 t;
    Ball *a;
    Ball *b;
    Vec2 n;
    u8 kind;
};

static inline Fx32 Dot(const Vec2 &a, const Vec2 &b) {
    return a.Dot(b);
}

/* Sweeps a ball against one side of the table; fills out with the hit time and wall normal. */
extern "C" s32 func_020ae670(Ball *ball, u8 side, Hit *out) {
    Fx32 dist;
    Fx32 vel;
    Fx32 num;
    Vec2 n(0, 0);

    switch (side) {
        case 0:
            dist = Fx32(data_02125a68[side][1] << 12) - ball->pos.y;
            num  = Fx32(data_02125a68[side][1] << 12) + ball->radius - ball->pos.y;
            vel  = ball->vel.y;
            n.y  = Fx32(0x1000);
            break;
        case 1:
            dist = Fx32(data_02125a68[side][0] << 12) - ball->pos.x;
            num  = Fx32(data_02125a68[side][0] << 12) - ball->radius - ball->pos.x;
            vel  = ball->vel.x;
            n.x  = Fx32(-0x1000);
            break;
        case 2:
            dist = Fx32(data_02125a68[side][1] << 12) - ball->pos.y;
            num  = Fx32(data_02125a68[side][1] << 12) - ball->radius - ball->pos.y;
            vel  = ball->vel.y;
            n.y  = Fx32(-0x1000);
            break;
        case 3:
            dist = Fx32(data_02125a68[side][0] << 12) - ball->pos.x;
            num  = Fx32(data_02125a68[side][0] << 12) + ball->radius - ball->pos.x;
            vel  = ball->vel.x;
            n.x  = Fx32(0x1000);
            break;
    }
    if (vel < Fx32(0x10) && vel > Fx32(-0x10)) {
        return 0;
    }
    if (Dot(ball->vel, n) >= Fx32(0)) {
        return 0;
    }
    if (dist * dist < ball->radius * ball->radius) {
        out->t    = Fx32(0);
        out->n    = n;
        out->a    = ball;
        out->b    = 0;
        out->kind = 1;
        return 1;
    }
    Fx32 t = num / vel;
    if (t >= Fx32(0) && t <= Fx32(0x1000)) {
        out->t    = t;
        out->n    = n;
        out->a    = ball;
        out->b    = 0;
        out->kind = 1;
        return 1;
    }
    return 0;
}
