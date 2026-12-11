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
    u8 f58;
    u8 f59;
    u8 pad5a[2];
    s32 state;
    u8 pad2[0x140 - 0x60];
    Map *map;
};

extern "C" void func_020c1d80(Cam *c, Fx32 dx, Fx32 dy) {
    if (c->state != 1) {
        return;
    }
    if (c->f59 != 0) {
        return;
    }
    Fx32 x = c->pos.x + dx;
    Fx32 y = c->pos.y + dy;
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
    c->f58  = 1;
    c->prev = Vec2(x, y);
}
