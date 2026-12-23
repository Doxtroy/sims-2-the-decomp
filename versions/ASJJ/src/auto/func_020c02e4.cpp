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
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Info {
    virtual void f0();
    virtual void f1();
    u8 pad4[0xd - 4];
    u8 owned;
};

struct Def {
    u8 pad0[0x20];
    s32 w;
    s32 h;
    u8 pad28[8];
    s32 wall;
};

struct Thing {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x130 - 0xc];
    Def *def;
};

struct Place {
    u8 b0;
    u8 x;
    u8 y;
    u8 dir;
};

struct Room {
    Place places[21];
    s32 count;
};

struct Save {
    u8 pad0[0x28];
    u16 stock[0x109a];
    u8 shift_336[8];
    s32 stockCount;
    u8 pad2160[0x41f8 - 0x2160];
    Room rooms[8];
    u8 pad44b8[0x44d8 - 0x44b8];
    s32 room;
    Thing *things[22];
};

struct Icon {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 idx;
    u8 padc[0x14 - 0xc];
    u32 attr;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x90 - 0x58];
    u8 pad90[4];
    u32 flags94;
    u8 pad98[0x108 - 0x98];
    s32 hw;
    s32 hh;
    u8 pad110[0x12c - 0x110];
    Thing *thing;
    Def *def;
    void *anim;
    s32 id;
    u8 pad13c[0x14c - 0x13c];
    s32 x;
    s32 y;
    u8 pad154[8];
    s32 spot;
    u8 pad160[8];
    u8 dir;
    u8 stock;
    u8 pad16a[3];
    u8 used;
    u8 owned;
};

extern "C" {
extern Save *data_0213df5c;
extern s32 data_027e0000;
extern Vec2 data_0213fc54[];

Info *func_0208c238(s32, s32);
Thing *func_020468a0(s32, s32, s32);
Thing *func_02014c28(Thing *, s32);
void func_02017378(Icon *, Fx32, Fx32, Fx32, Fx32);
void *func_0208aebc(s32);
void func_02016700(Icon *, void *);
void func_020be2d4(u8 *, s32, s32);
void func_020bfd3c(Icon *);
}

static inline void SwapScreen() {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void SetPrio(u32 *attr, s32 n) {
    *attr = (*attr & ~0xF000) | ((n & 15) << 12);
}

extern "C" void func_020c02e4(Icon *o) {
    s32 flag = 0;
    Info *info;
    Thing *t;
    Room *r;
    Place *pl;
    Save *g;
    u32 *attr;

    if (o->stock) {
        o->used = o->idx < data_0213df5c->stockCount;
        if (o->used) {
            o->id    = data_0213df5c->stock[o->idx];
            info     = func_0208c238(o->id, 0);
            o->owned = info->owned;
            if (info) {
                info->f1();
            }
            if (o->owned) {
                SwapScreen();
                t = func_020468a0(0x214, 0, 4);
                if (t) {
                    t = func_02014c28(t, o->id);
                }
                o->thing = t;
                SwapScreen();
                o->thing->flags &= ~1;
                o->x    = 0;
                o->y    = 0;
                o->dir  = 0;
                o->spot = -1;
            }
        }
        func_02017378(o, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
        o->pos = data_0213fc54[o->idx];
    } else {
        g       = data_0213df5c;
        r       = &g->rooms[g->room];
        o->used = o->idx < r->count;
        if (o->used) {
            pl       = &r->places[o->idx];
            o->owned = 1;
            o->thing = g->things[o->idx];
            o->x     = pl->x;
            o->y     = pl->y;
            o->dir   = pl->dir;
            o->spot  = -1;
            o->id    = o->thing->id;
            if (o->thing->def->wall == 1) {
                flag    = 1;
                o->spot = pl->x;
                o->x    = pl->y;
            }
        } else {
            func_02017378(o, Fx32(0), Fx32(0), Fx32(0), Fx32(0));
        }
    }
    if (o->used) {
        o->anim = func_0208aebc(o->id);
        attr    = &o->attr;
        *attr   = (*attr & ~0xC00) | 0x400;
        if (o->stock) {
            SetPrio(attr, o->idx + 1);
        } else {
            SetPrio(attr, 7);
        }
        func_02016700(o, o->anim);
    }
    if (o->used && o->owned) {
        o->def = o->thing->def;
        if (o->dir & 1) {
            func_020be2d4(o->pad90, o->def->h, o->def->w);
        } else {
            func_020be2d4(o->pad90, o->def->w, o->def->h);
        }
        if (flag) {
            func_020bfd3c(o);
        }
        if (!o->stock) {
            func_02017378(o, Fx32(0), Fx32(0), Fx32(o->hw << 15), Fx32(o->hh << 15));
        }
    }
    o->flags94 &= ~1;
    if (o->stock && o->used) {
        o->flags |= 1;
    } else {
        o->flags &= ~1;
    }
}
