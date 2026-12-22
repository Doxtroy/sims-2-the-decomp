/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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

struct Ent {
    u8 pad0[4];
    s32 flags;
    u8 pad8[2];
    u16 id;
    u8 padC[8];
    u32 lo : 12;
    u32 state : 4;
    u32 hi : 16;
    u8 pad18[0x38];
    Vec2 pos;
    u8 pad58[0x3C];
    u8 on;
};

struct V {
    virtual s32 Test();
};

struct World {
    u8 pad[0x4670];
    V *objs[4];
};

struct Obj {
    u8 pad0[0x30];
    Ent *f30;
    Ent *f34;
    Ent *a;
    Ent *b;
    u8 pad40[0x34];
    s32 f74;
    s32 text;
    u8 pad7c[0x58];
    Ent *ents[3];
    s32 idx;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern World *data_0213e434;
extern Anim data_0211f8f0[];
void func_02016708(Ent *, Anim *);
void func_02050b30(s32 a, s32 b, s32 c);
void func_02051a50(s32 a, s32 b, s32 c);
void *func_02052258(s32 a);
s32 func_02051338(s32 a, s32 b, s32 c, void *d, s32 e);
s32 func_0205166c(s32 a, s32 b, s32 c, s32 d, void *e, s32 f);
s32 func_02066728(V *);
void func_0203f144(s32 a, s32 b, s32 c);

void func_0206cd70(Obj *o, s32 idx) {
    func_02050b30(4, 1, 0x1B);
    func_02050b30(4, 2, 0x1B);
    func_02050b30(4, 4, 0x1B);
    func_02050b30(4, 5, 0x1B);
    func_02050b30(4, 6, 0x1F);
    func_02050b30(4, 7, 0x1F);
    func_02050b30(4, 8, 0x1F);
    func_02051a50(3, 0, 0);
    if (idx + 0x7B0 == 0) {
        o->text = func_02051338(1, 0x80, 0xB, func_02052258(0x72C), 1);
    } else {
        o->text = func_02051338(1, 0x80, 0xB, func_02052258(0x72C), 1);
        o->text = func_02051338(o->text, 0x30, 0x22, func_02052258(idx + 0x7B0), 0);
    }
    func_02051a50(0, 0, -1);
    o->text = func_0205166c(o->text, 0x30, 0x30, 0xC7, func_02052258(idx + 0x7B4), 0);
    o->f30->flags &= ~1;
    o->f74 = -1;
    if (func_02066728(data_0213e434->objs[idx])) {
        o->f34->flags &= ~1;
        o->f34->pos = o->ents[idx]->pos;
        if (data_0213e434->objs[idx]->Test()) {
            func_0203f144(0x8A5, 0x50, 0x10);
        } else {
            func_0203f144(0x1799, 0x50, 0x10);
        }
    } else {
        o->f34->flags |= 1;
        o->f34->pos = o->ents[idx]->pos;
        func_0203f144(0x1799, 0x50, 0x10);
    }
    Ent *a = o->a;
    if (a->on != 0) {
        a->state = 1;
        func_02016708(a, &data_0211f8f0[a->id * 2 + 2]);
        a->on = 0;
    }
    Ent *b = o->b;
    if (b->on != 0) {
        b->state = 1;
        func_02016708(b, &data_0211f8f0[b->id * 2 + 2]);
        b->on = 0;
    }
    o->idx = idx;
}
}
