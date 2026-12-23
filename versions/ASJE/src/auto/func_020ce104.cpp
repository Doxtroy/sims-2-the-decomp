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
    Spr *frame;
    Spr *cursor;
};

struct Obj {
    u8 pad[0x40];
    Row rows[5];
    u8 pad7c[0xc0 - 0x7c];
    s32 sel;
    s32 text;
};

struct Anim {
    u8 b[8];
};

struct Save {
    u8 pad[0xa4];
    s32 slot;
};

extern "C" {
extern Anim data_0212795c[];
extern Anim data_0212798c[];
extern u8 data_021278d4[];
extern u8 data_021278ec[];
extern u8 data_021278a4[];
extern u8 data_021278dc[];
extern u8 data_021278e4[];
extern u8 data_02127894[];
extern s32 data_0213d728;
extern Save data_0213d670;

s32 func_020521e0(s32);
s32 func_020512c0(s32, s32, s32, s32, s32);
Spr *func_02046814(s32, s32, s32);
Spr *func_020170c4(Spr *, s32);
void func_02049a88(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
s32 func_0204e1b8(s32, s32, s32, s32);
s32 func_0204e574(s32, s32, s32, s32, void *, s32, s32, s32);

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

void func_020ce104(Obj *o) {
    s32 h;
    s32 i;
    u8 j;

    o->sel = -1;
    h      = func_020512c0(1, 0x7f, 0xc, func_020521e0(0x7ea), 1);

    const Vec2 pos[5] = {
        Vec2(0xd2000, 0x20000), Vec2(0xd2000, 0x3e000), Vec2(0xd2000, 0x5c000), Vec2(0xd2000, 0x7a000), Vec2(0xd2000, 0x98000),
    };
    u8 name[0x14];

    for (i = 0; i < 3; i++) {
        Make(&o->rows[i].icon, 0, data_021278d4, pos[i].x, pos[i].y, 2);
        Make(&o->rows[i].cursor, 1, &data_0212795c[i], pos[i].x, pos[i].y, 1);
        o->rows[i].cursor->flags &= ~1;
        Make(&o->rows[i].frame, 3, &data_0212798c[i], pos[i].x, pos[i].y, 1);
    }
    Make(&o->rows[3].icon, 0, data_021278d4, pos[3].x, pos[3].y, 2);
    Make(&o->rows[3].cursor, 1, data_021278ec, pos[3].x, pos[3].y, 1);
    o->rows[3].cursor->flags &= ~1;
    Make(&o->rows[3].frame, 3, data_021278a4, pos[3].x, pos[3].y, 1);
    Make(&o->rows[4].icon, 0, data_021278d4, pos[4].x, pos[4].y, 2);
    Make(&o->rows[4].cursor, 1, data_021278dc, pos[4].x, pos[4].y, 1);
    o->rows[4].cursor->flags &= ~1;
    Make(&o->rows[4].frame, 3, data_021278e4, pos[4].x, pos[4].y, 1);
    h = func_020512c0(h, 0x35, data_02127894[4], func_020521e0(0x80f), 0);
    for (j = 0; j < 3; j++) {
        if (func_0204e1b8(data_0213d728, 2, data_0213d670.slot, j) != 0) {
            func_0204e574(data_0213d728, 2, data_0213d670.slot, j, name, 0x10, 0, 0);
            h = func_020512c0(h, 0x35, data_02127894[j], (s32) name, 0);
        }
    }
    func_020512c0(h, 0x35, data_02127894[3], o->text, 0);
}
}
