/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5eb8(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator*(s32 b) const {
        return Fx32((s32) (((s64) v * b + 0x800) >> 12));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Tile {
    Vec2 pos;
    u8 id;
    u8 pad[3];
};

struct Map {
    u8 pad[4];
    Tile tiles[150];
    u8 grid[24][32];
};

extern "C" {
extern s32 data_ov002_0214c220;

static inline s32 FxMul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline void Diff(const Vec2 &a, const Vec2 &b, Fx32 &dx, Fx32 &dy) {
    dx.v = FxMul((a.x - b.x).v, data_ov002_0214c220);
    dy.v = FxMul((a.y - b.y).v, data_ov002_0214c220);
}

Tile *func_020a4214(Map *o, Vec2 pos) {
    s32 row = (pos.y / Fx32(0x1b333)).v >> 12;
    s32 col = (pos.x / Fx32(0x1b333)).v >> 12;
    u8 idx;
    Tile *t;
    Fx32 dx;
    Fx32 dy;

    if (row < 0 || row >= 24 || col < 0 || col >= 32) {
        return 0;
    }
    idx = o->grid[row][col];
    if (idx == 0xff) {
        return 0;
    }
    t = &o->tiles[idx];
    Diff(pos, t->pos, dx, dy);
    if (dx * dx + dy * dy > Fx32(0x2f44000)) {
        return 0;
    }
    return t;
}
}
