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
    u8 pad[0x40];
    Spr *s40;
    Spr *s44;
    Spr *s48;
    Spr *s4c;
    Spr *s50;
    Spr *s54;
};

extern "C" {
extern u8 data_02127a10[];
extern u8 data_021279e0[];
extern u8 data_02127a28[];
extern u8 data_02127a38[];
extern u8 data_021279e8[];

s32 func_02052258(s32);
s32 func_02051338(s32, s32, s32, s32, s32);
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

void func_020cf958(Obj *o) {
    s32 h             = func_02051338(1, 0x7f, 0xc, func_02052258(0x7ea), 1);
    const Vec2 pos[4] = {
        Vec2(0xcf000, 0x20000),
        Vec2(0xcf000, 0x40000),
        Vec2(0xcf000, 0x60000),
        Vec2(0xcf000, 0x80000),
    };

    Make(&o->s40, 0, data_02127a10, pos[0].x, pos[0].y, 2);
    Make(&o->s44, 3, data_021279e0, pos[0].x, pos[0].y, 1);
    Make(&o->s48, 1, data_02127a28, pos[0].x, pos[0].y, 1);
    o->s48->f4 &= ~1;
    s32 h2 = func_02051338(h, 0x2f, 0x32, func_02052258(0x7ff), 0);

    Make(&o->s4c, 0, data_02127a10, pos[1].x, pos[1].y, 2);
    Make(&o->s50, 3, data_02127a38, pos[1].x, pos[1].y, 1);
    Make(&o->s54, 1, data_021279e8, pos[1].x, pos[1].y, 1);
    o->s54->f4 &= ~1;
    func_02051338(h2, 0x2f, 0x52, func_02052258(0x7fe), 0);
}
}
