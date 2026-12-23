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
    Row rows[8];
    u8 pada0[0xc0 - 0xa0];
    s32 sel;
    u8 padc4[4];
    void *buf;
};

struct Anim {
    u8 b[8];
};

struct Save {
    u8 pad[0xa4];
    s32 slot;
};

struct Rect {
    s16 x, y, w, h;
};

extern "C" {
extern Anim data_0212795c[];
extern Anim data_0212798c[];
extern u8 data_0212789c[];
extern u8 data_021278d4[];
extern u8 data_021278ac[];
extern u8 data_021278fc[];
extern u8 data_021278dc[];
extern u8 data_021278e4[];
extern Rect data_021279f4[];
extern u8 *data_0213e2f4;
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
void func_02050a78(void *, s32);
void *func_02046808(s32, s32, s32);
void func_0204630c(void *, s32, s32);

enum NameOff {
    NAME_OFF = 0x14
};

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

void func_020cebfc(Obj *o) {
    s32 h;
    s32 i;
    u8 j;
    u8 *p;

    o->sel = -1;
    h      = func_020512c0(1, 0x7f, 0xc, func_020521e0(0x7ea), 1);

    const Vec2 pos[8] = {
        Vec2(0x7b000, 0x1b000), Vec2(0x7b000, 0x3e000), Vec2(0x7b000, 0x61000), Vec2(0xf3000, 0x1b000),
        Vec2(0xf3000, 0x3e000), Vec2(0xf3000, 0x61000), Vec2(0xcb000, 0x81000), Vec2(0xcb000, 0xa1000),
    };

    for (i = 0; i < 6; i++) {
        Make(&o->rows[i].icon, 0, data_0212789c, pos[i].x, pos[i].y, 2);
        Make(&o->rows[i].cursor, 1, &data_0212795c[i], pos[i].x, pos[i].y, 1);
        o->rows[i].cursor->flags &= ~1;
        Make(&o->rows[i].frame, 3, &data_0212798c[i], pos[i].x, pos[i].y, 1);
    }
    Make(&o->rows[6].icon, 0, data_021278d4, pos[6].x, pos[6].y, 2);
    Make(&o->rows[6].cursor, 1, data_021278ac, pos[6].x, pos[6].y, 1);
    o->rows[6].cursor->flags &= ~1;
    Make(&o->rows[6].frame, 3, data_021278fc, pos[6].x, pos[6].y, 1);
    Make(&o->rows[7].icon, 0, data_021278d4, pos[7].x, pos[7].y, 2);
    Make(&o->rows[7].cursor, 1, data_021278dc, pos[7].x, pos[7].y, 1);
    o->rows[7].cursor->flags &= ~1;
    Make(&o->rows[7].frame, 3, data_021278e4, pos[7].x, pos[7].y, 1);
    o->buf = func_02046808(0x4400, 3, 4);
    func_0204630c(o->buf, 0, 0x4400);
    h = func_020512c0(h, 0x28, data_021279f4[7].y + 0x11, func_020521e0(0x80f), 0);
    p = *(u8 **) (data_0213e2f4 + 0x479c);
    p += 0x220;
    {
        NameOff off = NAME_OFF;
        func_02050a78(p + off, 0);
    }
    h = func_020512c0(h, 0x28, data_021279f4[6].y + 0x11, func_020521e0(0x810), 0);
    for (j = 0; j < 6; j++) {
        if (func_0204e1b8(data_0213d728, 1, data_0213d670.slot, j) != 0) {
            if (j < 3) {
                h = func_020512c0(h, 0x14, data_021279f4[j].y + 0x11, func_020521e0(0x1e0), 0);
            } else {
                h = func_020512c0(h, 0x8a, data_021279f4[j].y + 0x11, func_020521e0(0x1e0), 0);
            }
        }
    }
}
}
