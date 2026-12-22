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
    u32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Row {
    Spr *icon;
    Spr *cursor;
    Spr *unk8;
    Spr *frame;
};

struct Obj {
    u8 pad[0x4c];
    Row rows[4];
};

extern "C" {
extern u8 data_021278d4[];
extern u8 data_02127914[];
extern u8 data_021278ec[];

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

void func_020c9444(Obj *o) {
    const Vec2 pos[4] = {
        Vec2(0xcf000, 0x20000),
        Vec2(0xcf000, 0x40000),
        Vec2(0xcf000, 0x60000),
        Vec2(0xcf000, 0x80000),
    };
    s32 i;

    for (i = 0; i < 4; i++) {
        Make(&o->rows[i].icon, 0, data_021278d4, pos[i].x, pos[i].y, 1);
        Make(&o->rows[i].cursor, 1, data_02127914, pos[i].x, pos[i].y, 0);
        o->rows[i].cursor->flags &= ~1;
        Make(&o->rows[i].frame, 4, data_021278ec, pos[i].x, pos[i].y, 0);
        o->rows[i].frame->flags &= ~1;
    }
}
}
