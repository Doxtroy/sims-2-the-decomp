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
extern u8 data_021278d4[];
extern u8 data_02127914[];
extern u8 data_021278ec[];
extern u8 data_02127904[];

Spr *func_0204688c(s32, s32, s32);
Spr *func_020170c4(Spr *, s32);
void func_02049b00(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);

static inline void Make(Spr **pp, s32 pal, void *anim, Fx32 px, Fx32 py, s32 prio) {
    Spr *s = func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    *pp = s;
    func_02049b00(*pp, pal);
    func_02016708(*pp, anim);
    (*pp)->x.v = px.v;
    (*pp)->y.v = py.v;
    func_020168a4(*pp, prio);
}

void func_020c9694(Obj *o) {
    const Vec2 pos[4] = {
        Vec2(0xcf000, 0x20000),
        Vec2(0xcf000, 0x40000),
        Vec2(0xcf000, 0x60000),
        Vec2(0xcf000, 0x80000),
    };

    Make(&o->s4c, 0, data_021278d4, pos[0].x, pos[0].y, 1);
    Make(&o->s50, 1, data_02127914, pos[0].x, pos[0].y, 0);
    o->s50->f4 &= ~1;
    Make(&o->s58, 4, data_021278ec, pos[0].x, pos[0].y, 0);
    o->s58->f4 &= ~1;
    switch (o->state) {
        case 1:
        case 3:
            Make(&o->s5c[0], 0, data_02127904, pos[1].x, pos[1].y, 1);
            break;
        case 2:
            Make(&o->s5c[0], 0, data_02127904, pos[1].x, pos[1].y, 1);
            Make(&o->s5c[4], 0, data_02127904, pos[2].x, pos[2].y, 1);
            break;
    }
}
}
