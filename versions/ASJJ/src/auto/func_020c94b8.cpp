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
extern u8 data_02127400[];
extern u8 data_02127410[];
extern u8 data_02127408[];
extern u8 data_02127478[];
extern u8 data_02127428[];
extern u8 data_02127468[];
extern u8 data_02127460[];
extern u8 data_02127450[];
extern u8 data_02127470[];

Spr *func_020468a0(s32, s32, s32);
Spr *func_020170bc(Spr *, s32);
void func_02049b14(Spr *, s32);
void func_02016700(Spr *, void *);
void func_0201689c(Spr *, s32);

static inline void Make(Spr **pp, s32 pal, void *anim, Fx32 px, Fx32 py, s32 prio) {
    Spr *s = func_020468a0(0x74, 0, 4);
    if (s != 0) {
        s = func_020170bc(s, 0);
    }
    *pp = s;
    func_02049b14(*pp, pal);
    func_02016700(*pp, anim);
    (*pp)->x.v = px.v;
    (*pp)->y.v = py.v;
    func_0201689c(*pp, prio);
}

void func_020c94b8(Obj *o) {
    const Vec2 pos[4] = {
        Vec2(0xcf000, 0x20000),
        Vec2(0xcf000, 0x40000),
        Vec2(0xcf000, 0x60000),
        Vec2(0xcf000, 0x80000),
    };
    s32 i;

    for (i = 0; i < 4; i++) {
        Make(&o->rows[i].icon, 0, data_02127400, pos[i].x, pos[i].y, 1);
    }
    Make(&o->rows[0].cursor, 1, data_02127410, pos[0].x, pos[0].y, 0);
    Make(&o->rows[1].cursor, 1, data_02127408, pos[1].x, pos[1].y, 0);
    Make(&o->rows[2].cursor, 1, data_02127478, pos[2].x, pos[2].y, 0);
    Make(&o->rows[3].cursor, 1, data_02127428, pos[3].x, pos[3].y, 0);
    o->rows[0].cursor->flags &= ~1;
    o->rows[1].cursor->flags &= ~1;
    o->rows[2].cursor->flags &= ~1;
    o->rows[3].cursor->flags &= ~1;
    Make(&o->rows[0].frame, 4, data_02127468, pos[0].x, pos[0].y, 0);
    Make(&o->rows[1].frame, 4, data_02127460, pos[1].x, pos[1].y, 0);
    Make(&o->rows[2].frame, 4, data_02127450, pos[2].x, pos[2].y, 0);
    Make(&o->rows[3].frame, 4, data_02127470, pos[3].x, pos[3].y, 0);
}
}
