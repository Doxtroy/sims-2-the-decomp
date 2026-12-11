/* compiler: 1.2/b56 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x1a];
};

struct Ent {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 pad0f;
};

struct Sim {
    void *spr;
    s32 f4;
    Fx32 rot;
    s32 fc;
    u8 f10;
    u8 target;
    u8 x;
    u8 y;
    u8 dirty;
    u8 pad15[3];
};

struct Obj {
    u8 pad0[0x28];
    Ent e[3];
    Sim s[4];
    u8 padb8[0xc9f4 - 0xb8];
    u8 state;
    u8 mode;
    u8 padc9f6[0xca0c - 0xc9f6];
    u8 who;
};

extern "C" {
extern Tbl data_ov000_0214ebd8[];
extern u8 data_ov000_0214e98c[];
void func_02016708(void *, void *);
void func_02015578(void *, Fx32, Fx32, s16);
u16 func_0204ca70(u16);
}

static inline s32 GetAttr(Ent *e, s32 x, s32 y) {
    const Tbl *t = &data_ov000_0214ebd8[e->type];
    u8 rx        = t->x0 - t->x1;
    u8 ry        = t->y0 - t->y1;
    if (x >= rx && x < rx + t->w && y >= ry && y < ry + t->h) {
        return e->attr[(y - ry) * t->w + (x - rx)];
    }
    return 0xf;
}

extern "C" void func_ov000_0214aab8(Obj *o, s32 idx) {
    Sim *s;
    s32 n;
    s32 cand[4];
    s32 i;
    const Tbl *t;

    s = &o->s[idx];
    n = 0;
    if (s->dirty == 1) {
        s->dirty = 0;
        func_02016708(s->spr, data_ov000_0214e98c);
        func_02015578(s->spr, Fx32(0x1000), Fx32(0x1000), (s->rot * Fx32(0x517c)).v - 0x4000);
    }
    for (i = 0; i < 3; i++) {
        if (o->e[i].type != 5 && o->e[i].f0c < 0xa00 && (o->mode != 3 || o->who != s->target) && o->state <= 2) {
            cand[n++] = i;
        }
    }
    if (n > 0) {
        s->target = cand[func_0204ca70(n - 1)];
        t         = &data_ov000_0214ebd8[o->e[s->target].type];
        do {
            s->x = t->x0 - t->x1 + func_0204ca70(t->w);
            s->y = t->y0 - t->y1 + func_0204ca70(t->h);
        } while (GetAttr(&o->e[s->target], s->x, s->y) != 0xd);
    } else {
        s->target = 3;
    }
}
