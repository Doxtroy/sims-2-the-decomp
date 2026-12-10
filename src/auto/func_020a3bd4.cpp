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
    u16 cells[770];
    s32 next;
};

struct Entry {
    u16 w[10];
    s32 total;
};

extern "C" {
s32 func_0204ca70(u16 n);
extern u8 data_0212525c[][32];
extern Entry data_021251e4[];

void func_020a3bd4(Map *o, s32 i, s32 id) {
    s32 col;
    s32 row;
    Tile *t;
    s32 c = o->cells[o->next++];
    t     = &o->tiles[i];
    row   = c >> 5;
    col   = c & 0x1f;
    if (id == -1) {
        Entry *e = &data_021251e4[data_0212525c[row][col]];
        s32 r    = func_0204ca70(e->total - 1);
        s32 sum  = 0;
        s32 j;
        t->id = 0;
        for (j = 0; j < 9; j++) {
            sum += e->w[j];
            if (r < sum) {
                t->id = j;
                break;
            }
        }
    } else {
        t->id = id;
    }
    t->b9             = func_0204ca70(0xff);
    t->pos.x          = Fx32(col << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(func_0204ca70(0xfff)) * Fx32(0xd999);
    t->pos.y          = Fx32(row << 12) * Fx32(0x1b333) + Fx32(0x6ccc) + Fx32(func_0204ca70(0xfff)) * Fx32(0xd999);
    o->grid[row][col] = i;
    o->count++;
}
}
