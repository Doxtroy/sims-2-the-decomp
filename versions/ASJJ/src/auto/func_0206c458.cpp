/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

struct Fx32 {
    s32 v;
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Spr {
    u8 pad[4];
    u32 flags;
    u8 pad8[0x50 - 8];
    Vec2 pos;
};

struct Game {
    u8 pad[0x28];
    u16 ids[(0x2164 - 0x28) / 2];
    s32 n;
};

struct O {
    u8 pad[0x18];
    Spr *spr[6];
    u8 pad30[0x10];
    V *items[6];
    s32 vals[6];
    s32 count;
};

extern "C" {
V *func_0208c238(s32, s32);
s32 func_0208aebc(s32);
void func_02016700(Spr *, s32);
extern Game *data_0213df5c;
extern Vec2 data_0213dff8[];

void func_0206c458(O *o) {
    s32 i;
    s32 j;
    u16 id;

    for (i = 0; i < o->count; i++) {
        if (o->items[i] != 0) {
            o->items[i]->f1();
        }
        o->items[i] = 0;
    }
    o->count = 0;
    for (j = 0; j < data_0213df5c->n; j++) {
        id                 = data_0213df5c->ids[j];
        o->items[o->count] = func_0208c238(id, 0);
        o->vals[o->count]  = func_0208aebc(id);
        func_02016700(o->spr[o->count], o->vals[o->count]);
        o->spr[o->count]->flags |= 1;
        o->spr[o->count]->pos = data_0213dff8[o->count];
        o->count++;
    }
    for (i = o->count; i < 6; i++) {
        o->spr[i]->flags &= ~1;
    }
}
}
