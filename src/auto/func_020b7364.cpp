/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &a, const Fx32 &b) {
        x.v = a.v;
        y.v = b.v;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Fx32 LenSq() const {
        return x * x + y * y;
    }
};

struct Shot {
    s8 x;
    s8 y;
    s8 dx;
    s8 dy;
    u8 on;
};

struct Enemy {
    s8 frame;
    s8 x;
    s8 y;
    s8 hp;
    s8 wait;
    u8 on;
};

struct Game {
    u8 level;
    u8 pad1[3];
    u8 *screen;
    s8 frame;
    s8 rx;
    s8 ry;
    s8 x;
    s8 y;
    s8 dx;
    s8 dy;
    Shot shots[4];
    u8 pad23;
    u32 score;
    u32 best;
    s8 lives;
    u8 key;
    u8 pad2e[2];
    Enemy en[10];
};

extern "C" {
extern Game *data_0213f974;
extern u8 data_0212673c[][4][4][8][8];
void func_020b7890(void);
s32 func_020d5680(s32, u8 *);
void func_020b7364(void);
}

/* Moves every enemy one pixel towards the player every other frame (walls are tile 1), then tests it against the
   player (closer than 16 pixels costs a life, the last one restarts the game) and against the four shots. */
void func_020b7364(void) {
    u8 i;
    u8 j;
    u8 k;

    for (i = 0; i < 10; i++) {
        if (data_0213f974->en[i].on != 0) {
            if (data_0213f974->en[i].wait == 0) {
                data_0213f974->en[i].wait = 1;
                s8 ox                     = data_0213f974->en[i].x;
                s8 oy                     = data_0213f974->en[i].y;
                if (data_0213f974->x < data_0213f974->en[i].x) {
                    data_0213f974->en[i].x--;
                    if (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->en[i].y / 16]
                                     [data_0213f974->en[i].x / 16] == 1 ||
                        data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx]
                                     [(data_0213f974->en[i].y + 16) / 16][data_0213f974->en[i].x / 16] == 1) {
                        data_0213f974->en[i].x = ox;
                    }
                }
                if (data_0213f974->x > data_0213f974->en[i].x) {
                    data_0213f974->en[i].x++;
                    if (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->en[i].y / 16]
                                     [(data_0213f974->en[i].x + 16) / 16] == 1 ||
                        data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx]
                                     [(data_0213f974->en[i].y + 16) / 16][(data_0213f974->en[i].x + 16) / 16] == 1) {
                        data_0213f974->en[i].x = ox;
                    }
                }
                if (data_0213f974->y < data_0213f974->en[i].y) {
                    data_0213f974->en[i].y--;
                    if (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->en[i].y / 16]
                                     [data_0213f974->en[i].x / 16] == 1 ||
                        data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->en[i].y / 16]
                                     [(data_0213f974->en[i].x + 16) / 16] == 1) {
                        data_0213f974->en[i].y = oy;
                    }
                }
                if (data_0213f974->y > data_0213f974->en[i].y) {
                    data_0213f974->en[i].y++;
                    if (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx]
                                     [(data_0213f974->en[i].y + 16) / 16][data_0213f974->en[i].x / 16] == 1 ||
                        data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx]
                                     [(data_0213f974->en[i].y + 16) / 16][(data_0213f974->en[i].x + 16) / 16] == 1) {
                        data_0213f974->en[i].y = oy;
                    }
                }
            } else {
                data_0213f974->en[i].wait--;
            }
            Vec2 pos(Fx32(data_0213f974->en[i].x << 12), Fx32(data_0213f974->en[i].y << 12));
            if ((Vec2(Fx32(data_0213f974->x << 12), Fx32(data_0213f974->y << 12)) - pos).LenSq() <= Fx32(0x100000)) {
                data_0213f974->en[i].on = 0;
                data_0213f974->lives--;
                if (data_0213f974->lives <= 0) {
                    data_0213f974->score = 0;
                    data_0213f974->level = 0;
                    data_0213f974->rx    = 0;
                    data_0213f974->ry    = 0;
                    data_0213f974->x     = 0x10;
                    data_0213f974->y     = 0x10;
                    data_0213f974->dx    = 1;
                    data_0213f974->dy    = 0;
                    data_0213f974->lives = 10;
                    data_0213f974->frame = 0;
                    data_0213f974->key   = 0;
                    for (k = 0; k < 4; k++) {
                        data_0213f974->shots[k].on = 0;
                    }
                    func_020b7890();
                    return;
                }
            } else {
                for (j = 0; j < 4; j++) {
                    if (data_0213f974->shots[j].on != 0 && data_0213f974->shots[j].x + 8 > data_0213f974->en[i].x &&
                        data_0213f974->shots[j].x + 8 < data_0213f974->en[i].x + 16 &&
                        data_0213f974->shots[j].y + 8 > data_0213f974->en[i].y &&
                        data_0213f974->shots[j].y + 8 < data_0213f974->en[i].y + 16) {
                        func_020d5680(0x28, data_0213f974->screen + 0x78);
                        data_0213f974->en[i].hp--;
                        data_0213f974->shots[j].on = 0;
                        if (data_0213f974->en[i].hp <= 0) {
                            data_0213f974->en[i].on = 0;
                            data_0213f974->score += 10;
                            if (data_0213f974->score > data_0213f974->best) {
                                data_0213f974->best = data_0213f974->score;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
}
