/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator*(s64 b) const {
        return Fx32((s32) ((v * b + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    s32 ToInt() const {
        return v >> 12;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        return Vec2(x + b.x, y + b.y);
    }
    Vec2 &operator+=(const Vec2 &b) {
        *this = *this + b;
        return *this;
    }
    Vec2 operator*(const Fx32 &s) const {
        return Vec2(x * s, y * s);
    }
    Vec2 operator*(s64 s) const {
        return Vec2(x * s, y * s);
    }
    Vec2 &operator*=(s64 s) {
        *this = *this * s;
        return *this;
    }
    Fx32 LengthSq() const {
        return x * x + y * y;
    }
    bool operator==(const Vec2 &b) const {
        return x == b.x && y == b.y;
    }
    bool operator!=(const Vec2 &b) const {
        return !(*this == b);
    }
};

enum BallKind {
    BALL_CUE,
    BALL_TARGET,
    BALL_POTTED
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
    Hit() :
        n(0, 0) {}
    void Init(Fx32 r) {
        t    = r;
        a    = 0;
        b    = 0;
        kind = 3;
    }
};

struct Game {
    u8 *f0;
    Ball ball[7];
    u8 state;
    u8 timer;
    u8 x;
    u8 y;
    u32 score;
    u32 bonus;
};

extern "C" {
extern Game *data_0213e22c;
extern u8 data_021256e4[][2];
extern u16 data_02125734[];
s32 func_020ae588(Ball *ball, u8 side, Hit *out);
s32 func_020ae4d8(Ball *ball, u8 i, Hit *out);
s32 func_020ae0e4(Ball *a, Ball *b, Hit *out);
void func_020adad4(Hit *h);
void func_020ada18(s32, s32, u16 *, s32);
}

static inline void ResetBall(s32 i) {
    Ball *b   = &data_0213e22c->ball[i];
    b->pos.x  = Fx32(data_021256e4[i][0] << 12);
    b->pos.y  = Fx32(data_021256e4[i][1] << 12);
    b->vel.x  = Fx32(0);
    b->vel.y  = Fx32(0);
    b->kind   = i == 0 ? BALL_CUE : BALL_TARGET;
    b->radius = Fx32(0x8000);
}

static inline void ResetBalls() {
    for (s32 i = 0; i < 7; i++) {
        ResetBall(i);
    }
}

/* Table minigame step: moves the balls from hit to hit for one frame, applies friction, draws them and,
   once everything stands still after a shot, racks the table again or puts the cue ball back. */
extern "C" void func_020ae91c(void) {
    s32 n;
    s32 j;
    Fx32 rem = Fx32(0x1000);

    for (n = 0; n < 20 && rem > Fx32(0x20); n++) {
        Hit hit;
        hit.Init(rem);
        for (s32 i = 0; i < 7 && hit.t > Fx32(0); i++) {
            Ball *b = &data_0213e22c->ball[i];
            if (b->kind == BALL_POTTED) {
                continue;
            }
            for (j = 0; j < 4 && hit.t > Fx32(0); j++) {
                func_020ae588(b, j, &hit);
            }
            for (j = 0; j < 6; j++) {
                func_020ae4d8(b, j, &hit);
            }
            for (s32 k = i + 1; k < 7 && hit.t > Fx32(0); k++) {
                if (data_0213e22c->ball[k].kind != BALL_POTTED) {
                    func_020ae0e4(b, &data_0213e22c->ball[k], &hit);
                }
            }
        }
        rem -= hit.t;
        hit.t -= Fx32(0xcc);
        if (hit.t > Fx32(0)) {
            for (s32 m = 0; m < 7; m++) {
                Ball *b = &data_0213e22c->ball[m];
                b->pos += b->vel * hit.t;
            }
        }
        func_020adad4(&hit);
    }

    s32 moving  = 0;
    s32 cleared = 1;
    for (s32 i = 0; i < 7; i++) {
        Ball *b = &data_0213e22c->ball[i];
        if (b->kind == BALL_POTTED) {
            continue;
        }
        if (b->kind != BALL_CUE) {
            cleared = 0;
        }
        b->vel *= (s64) 0xf33; /* 0.95 */
        if (b->vel.LengthSq() < Fx32(0x28)) {
            b->vel = Vec2(0, 0);
        }
        if (b->vel != Vec2(0, 0)) {
            moving = 1;
        }
        func_020ada18((u8) (b->pos.x - b->radius).ToInt(), (u8) (b->pos.y - b->radius).ToInt(), data_02125734,
                      (u8) (i == 0 ? 1 : 3));
    }
    if (moving) {
        return;
    }
    if (data_0213e22c->state != 2) {
        return;
    }
    data_0213e22c->state = 0;
    if (cleared == 1) {
        ResetBalls();
        data_0213e22c->score = 0;
        data_0213e22c->bonus = 200;
    } else {
        ResetBall(0);
        data_0213e22c->bonus -= 20;
        if (data_0213e22c->bonus < 50) {
            data_0213e22c->bonus = 50;
        }
    }
}
