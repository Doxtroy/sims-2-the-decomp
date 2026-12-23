/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5938(s32);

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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

static inline Fx32 Sqrt(const Fx32 &a) {
    return Fx32(func_020f5938(a.v));
}

struct Vec2 {
    Fx32 x, y;
    Vec2() :
        x(0),
        y(0) {}
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Vec2 operator*(const Fx32 &s) const {
        return Vec2(x * s, y * s);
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

struct Game {
    u8 *f0;
    Ball ball;
    u8 pad1c[0xac - 0x1c];
    u8 state;
    u8 timer;
    u8 x;
    u8 y;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 trig;
};

extern "C" {
extern Pad *data_0213996c;
extern Game *data_0213e22c;
extern u16 data_02125788[][16];
extern u16 data_02125714[];
void func_020ada18(s32, s32, u16 *, s32);
Fx32 func_020ae06c(const Vec2 *);
void func_020ae038(Fx32 *, double);
s32 func_02067128(const Fx32 *, Fx32);
void func_0201534c(Fx32 *, s32);
Fx32 func_020ae010(const Fx32 *, Fx32);
void func_020adfa0(Vec2 *, const Fx32 *);
void func_020adf78(Vec2 *);
void func_020d516c(s32, void *);
}

static inline Fx32 Recip(const Fx32 &a) {
    Fx32 one;
    func_0201534c(&one, 1);
    return func_020ae010(&one, a);
}

static inline void Normalize(Vec2 *v) {
    Fx32 len = func_020ae06c(v);
    Fx32 eps;
    func_020ae038(&eps, 0.0002f);
    if (func_02067128(&len, eps)) {
        Fx32 inv = Recip(len);
        func_020adfa0(v, &inv);
    } else {
        func_020adf78(v);
    }
}

/* The stack slots of Normalize's locals depend on how deep it is inlined: these forwarders give the original depth. */
static inline void Norm2(Vec2 *v) {
    Normalize(v);
}

static inline void Norm3(Vec2 *v) {
    Norm2(v);
}

static inline void Norm4(Vec2 *v) {
    Norm3(v);
}

static inline void Norm5(Vec2 *v) {
    Norm4(v);
}

static inline void Norm6(Vec2 *v) {
    Norm5(v);
}

/* Table minigame: moves the aim with left/right, then runs the power meter and shoots the ball. */
extern "C" void func_020aef50(void) {
    if (data_0213996c->held & 0x20) {
        s32 n = data_0213e22c->x - 2;
        if (n > 0) {
            data_0213e22c->x = n;
        }
    } else if (data_0213996c->held & 0x10) {
        s32 n = data_0213e22c->x + 2;
        if (n < 0x7f) {
            data_0213e22c->x = n;
        }
    }
    switch (data_0213e22c->state) {
        case 0:
            if (data_0213996c->trig & 2) {
                data_0213e22c->state = 1;
                data_0213e22c->timer = 0;
            }
            break;
        case 1: {
            data_0213e22c->timer++;
            if (data_0213e22c->timer >= 0x40) {
                data_0213e22c->timer = 0;
            }
            u8 power = (data_0213e22c->timer > 0x20 ? 0x40 - data_0213e22c->timer : data_0213e22c->timer) / 2;
            func_020ada18(2, 0x6e, data_02125788[power], 1);
            if (data_0213996c->trig & 2) {
                if (Fx32(data_0213e22c->x << 12) < data_0213e22c->ball.pos.x + data_0213e22c->ball.radius &&
                    Fx32(data_0213e22c->x << 12) >= data_0213e22c->ball.pos.x - data_0213e22c->ball.radius) {
                    /* where the vertical line at x meets the ball: y^2 + b*y + c = 0 */
                    Vec2 p;
                    p.x    = Fx32(data_0213e22c->x << 12);
                    Fx32 b = Fx32(-0x2000) * data_0213e22c->ball.pos.y;
                    Fx32 c = Fx32((data_0213e22c->x * data_0213e22c->x) << 12) -
                             Fx32(data_0213e22c->x << 13) * data_0213e22c->ball.pos.x +
                             data_0213e22c->ball.pos.x * data_0213e22c->ball.pos.x +
                             data_0213e22c->ball.pos.y * data_0213e22c->ball.pos.y -
                             data_0213e22c->ball.radius * data_0213e22c->ball.radius;
                    Fx32 disc = b * b - Fx32(0x4000) * c;
                    if (disc >= Fx32(0)) {
                        Fx32 root = Sqrt(disc);
                        p.y       = (-b + root) * Fx32(0x800);
                        Vec2 dir  = p - data_0213e22c->ball.pos;
                        Norm6(&dir);
                        Vec2 shot;
                        shot.x                  = Fx32(0);
                        shot.y                  = Fx32(-0x1800) * Fx32((power + 4) << 12);
                        data_0213e22c->ball.vel = dir * dir.Dot(shot);
                        data_0213e22c->state    = 2;
                        func_020d516c(0x264, data_0213e22c->f0 + 0x78);
                    }
                } else {
                    data_0213e22c->state = 0;
                }
            }
            break;
        }
    }
    func_020ada18(data_0213e22c->x, data_0213e22c->y, data_02125714, 1);
}
