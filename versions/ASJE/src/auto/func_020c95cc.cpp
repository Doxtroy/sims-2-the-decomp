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
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
};

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Obj {
    u8 pad[0x24];
    s32 state;
    u8 pad28[0x4c - 0x28];
    Spr *s4c;
    Spr *s50;
    Spr *s54;
    Spr *s58;
    Spr *s5c[5];
};

extern "C" {
extern u8 data_02127798[];
extern u8 data_021277d8[];
extern u8 data_021277b0[];
extern u8 data_021277c8[];

Spr *func_02046814(s32, s32, s32);
Spr *func_020170c4(Spr *, s32);
void func_02049a88(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);

static inline void Make(Spr **pp, s32 pal, void *anim, Fx32 px, Fx32 py, s32 prio) {
    Spr *s = func_02046814(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    *pp = s;
    func_02049a88(*pp, pal);
    func_02016708(*pp, anim);
    (*pp)->x.v = px.v;
    (*pp)->y.v = py.v;
    func_020168a4(*pp, prio);
}

void func_020c95cc(Obj *o) {
    const Vec2 pos[4] = {
        Vec2(0xcf000, 0x20000),
        Vec2(0xcf000, 0x40000),
        Vec2(0xcf000, 0x60000),
        Vec2(0xcf000, 0x80000),
    };

    Make(&o->s4c, 0, data_02127798, pos[0].x, pos[0].y, 1);
    Make(&o->s50, 1, data_021277d8, pos[0].x, pos[0].y, 0);
    o->s50->f4 &= ~1;
    Make(&o->s58, 4, data_021277b0, pos[0].x, pos[0].y, 0);
    o->s58->f4 &= ~1;
    switch (o->state) {
        case 1:
        case 3:
            Make(&o->s5c[0], 0, data_021277c8, pos[1].x, pos[1].y, 1);
            break;
        case 2:
            Make(&o->s5c[0], 0, data_021277c8, pos[1].x, pos[1].y, 1);
            Make(&o->s5c[4], 0, data_021277c8, pos[2].x, pos[2].y, 1);
            break;
    }
}
}
