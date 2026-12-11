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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &ax, const Fx32 &ay) {
        x.v = ax.v;
        y.v = ay.v;
    }
    Vec2 &operator=(const Vec2 &b) {
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
    void Set(const Vec2 &b) {
        x = b.x;
        y = b.y;
    }
};

struct Map {
    u8 pad[0x10];
    u16 w;
    u16 h;
};

struct Cam {
    u8 pad[0x48];
    Vec2 pos;
    Vec2 prev;
    u8 pad2[0x140 - 0x58];
    Map *map;
};

extern "C" void func_020c1c64(Cam *c, s32 dx, s32 dy) {
    Fx32 x = c->pos.x + Fx32(dx << 12);
    Fx32 y = c->pos.y + Fx32(dy << 12);
    if (x < Fx32(0)) {
        x = Fx32(0);
    } else if (x + Fx32(0xb0000) >= Fx32(c->map->w << 12)) {
        x = Fx32((c->map->w - 0xb0) << 12);
    }
    if (y < Fx32(0)) {
        y = Fx32(0);
    } else if (y + Fx32(0x7c000) >= Fx32(c->map->h << 12)) {
        y = Fx32((c->map->h - 0x7c) << 12);
    }
    c->pos = Vec2(x, y);
    c->prev.Set(c->pos);
}
