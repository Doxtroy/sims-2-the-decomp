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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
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
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Vec2(const Vec2 &b) {
        *this = b;
    }
    Vec2 &operator+=(const Vec2 &b) {
        *this = *this + b;
        return *this;
    }
    Vec2 &operator-=(const Vec2 &b) {
        *this = *this - b;
        return *this;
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

struct Hit {
    Fx32 t;
    Ball *a;
    Ball *b;
    Vec2 n;
    u8 kind;
};

struct Game {
    u8 *unk0;
    u8 pad4[0xb0 - 4];
    s32 score;
    s32 bonus;
};

extern "C" {
extern Game *data_0213e5c4;
Fx32 func_020ae154(const Vec2 *);
void func_020ae120(Fx32 *, double);
s32 func_0206709c(const Fx32 *, Fx32);
void func_02015354(Fx32 *, s32);
void func_020ae0f8(Fx32 *, const Fx32 *, Fx32);
void func_020ae088(Vec2 *, const Fx32 *);
void func_020ae060(Vec2 *);
s32 func_020d5544(s32, u8 *);
void func_020d4da0(s32, s32);
}

static inline void Norm1(Vec2 *v) {
    Fx32 len = func_020ae154(v);
    Fx32 eps;
    Fx32 inv;
    Fx32 one;
    func_020ae120(&eps, 0.0002f);
    if (func_0206709c(&len, eps)) {
        func_02015354(&one, 1);
        func_020ae0f8(&inv, &one, len);
        func_020ae088(v, &inv);
    } else {
        func_020ae060(v);
    }
}

static inline void Norm2(Vec2 *v) {
    Norm1(v);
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

static inline Fx32 Dot(const Vec2 &a, const Vec2 &b) {
    return a.Dot(b);
}

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
}

/* Applies the response of one hit: ball against ball, wall or pocket, then plays the hit sound. */
extern "C" void func_020adbbc(Hit *h) {
    Fx32 power = -Fx32(0x1000);

    switch (h->kind) {
        case 0: {
            Vec2 dv = h->b->vel - h->a->vel;
            Vec2 n(h->n);
            Norm6(&n);
            Fx32 j   = -Dot(dv, n);
            Vec2 imp = n * j;
            h->a->vel -= imp;
            h->b->vel += imp;
            power = Abs(j);
            break;
        }
        case 1: {
            Vec2 n(h->n);
            Norm6(&n);
            Fx32 j   = -Dot(h->a->vel, n);
            Vec2 imp = n * j * Fx32(0x2000);
            h->a->vel += imp;
            power = Abs(j);
            break;
        }
        case 2:
            if (h->a->kind == 1) {
                data_0213e5c4->score += data_0213e5c4->bonus;
            }
            h->a->kind = 2;
            func_020d5544(0x26, data_0213e5c4->unk0 + 0x78);
            break;
        case 3:
            break;
    }
    if (power <= Fx32(0)) {
        return;
    }
    s32 vol = power.v >> 7;
    if (vol > 0x40) {
        vol = 0x40;
    }
    func_020d4da0(func_020d5544(0x264, data_0213e5c4->unk0 + 0x78), vol);
}
