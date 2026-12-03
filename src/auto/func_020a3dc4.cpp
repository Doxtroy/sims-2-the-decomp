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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Tile {
    Vec2 pos;
    u8 id;
    u8 b9;
    u8 pad[2];
};

struct Map {
    s32 count;
    Tile tiles[150];
    u8 grid[24][32];
};

extern "C" {
s32 func_0204ca70(u16 n);

void func_020a3dc4(Map *o) {
    Tile *t        = &o->tiles[o->count];
    t->id          = 8;
    t->b9          = func_0204ca70(0xff);
    t->pos.x       = Fx32(5 << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(func_0204ca70(0xfff)) * Fx32(0xd999);
    t->pos.y       = Fx32(14 << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(func_0204ca70(0xfff)) * Fx32(0xd999);
    o->grid[14][5] = o->count;
    o->count++;
}
}
