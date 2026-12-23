/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s16 ToS16() const {
        return v >> 4;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Obj {
    u8 pad[0x24];
    s16 timer;
    s16 arg;
    u8 state;
    u8 pad29[3];
    s32 n;
};

struct Cur {
    s32 f0;
    s32 id;
    u8 pad8[0x10 - 0x8];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    s32 f24;
    s32 f28;
};

struct Game {
    u8 pad[0x19];
    u8 f19;
    u8 pad1a[0xda8 - 0x1a];
    Cur *cur;
    u8 paddac[0xe10 - 0xdac];
    s32 mode;
};

struct Elem {
    u8 pad[0x14];
    u32 flags;
    u8 pad18[0x4a - 0x18];
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    u8 pad52[2];
    s32 x;
    s32 y;
    u8 pad5c[0x74 - 0x5c];
};

struct Slot {
    u32 flags;
    u8 pad[4];
    Elem e[4];
};

struct Pad {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
};

struct Save {
    u8 pad[0x50];
    u8 f50;
};

extern "C" {
extern Game *data_02139a84;
extern s32 data_027e0000;
extern Slot data_02138f18[];
extern Pad *data_0213d43c;
extern Save *data_0213df5c;
void func_0204811c(Game *, s32, s32, s32, s32, s32);
void func_0203c574(void);
}

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
}

/* State 5 zooms layer 3 of the current screen: the scale is 1 / (0.25 to 0.27) over a 40 frame cycle and the
   layer origin follows it. The other states start a screen change on the flag, the timer or the input bit. */
extern "C" void func_02054388(Obj *p) {
    if (p->state == 4) {
        Game *g = data_02139a84;
        u8 st   = g->f19;
        g->f19  = 0;
        if (st == 0) {
            return;
        }
        func_0204811c(data_02139a84, 0x26, 0, 0x18, 0, 3);
        func_0204811c(data_02139a84, 0x2b, 1, 3, 0x32, 0);
        return;
    }
    if (p->state == 5) {
        Fx32 t = Abs(Fx32(p->n << 12) / Fx32(0x14000));
        Fx32 d = t * Fx32(0x400) + (Fx32(0x1000) - t) * Fx32(0x451);
        Fx32 s = Fx32(0x1000) / d;
        Fx32 x = Fx32(-0x80000) * s + Fx32(0xc0000);
        Fx32 y = Fx32(-0x60000) * s + Fx32(0x80000);
        p->n++;
        if (p->n > 20) {
            p->n = -20;
        }
        Elem *e = &data_02138f18[data_027e0000].e[3];
        e->flags |= 0x502;
        e->x  = x.v >> 4;
        e->y  = y.v >> 4;
        s16 m = s.ToS16();
        e->pa = m;
        e->pb = 0;
        e->pc = 0;
        e->pd = m;
        return;
    }
    if (p->state == 6) {
        return;
    }
    s16 c    = p->timer;
    p->timer = c - 1;
    if (c > 0 && p->state != 0) {
        return;
    }
    u8 st = p->state;
    if (st != 0) {
        func_0204811c(data_02139a84, 0x2b, 1, st - 1, p->arg, 0);
        return;
    }
    if (st != 0) {
        return;
    }
    if (data_0213d43c->b4 == 0) {
        return;
    }
    Game *g = data_02139a84;
    if (g->mode != 0x32) {
        return;
    }
    Cur *q = g->cur;
    s32 k;
    if (q != 0) {
        k = q->id;
    } else {
        k = 0x32;
    }
    if (k == 0x26) {
        if (q->f10 == 0) {
            func_0204811c(g, q->f24, 0, 0, data_0213df5c->f50, 0xf);
        } else {
            func_0204811c(g, q->f24, 0, 0, 0, 0);
        }
        func_0204811c(data_02139a84, q->f28, 1, 0, 0, 0);
        func_0203c574();
        return;
    }
    func_0204811c(g, 0x18, 0, 0, 0, 0);
    func_0204811c(data_02139a84, 0, 1, 0, 0, 0);
    func_0203c574();
}
