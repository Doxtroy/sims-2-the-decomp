/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &ax, const Fx32 &ay) :
        x(ax),
        y(ay) {}
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Fx32 LenSq() const {
        return x * x + y * y;
    }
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

struct Need {
    virtual void f0();
    virtual void f1();
    virtual s32 Test();
    virtual void Use(s32 slot);
    s32 f4;
    s32 f8;
};

struct Info {
    u8 pad0[0x10];
    s16 f10;
};

struct V {
    virtual s32 Test();
    virtual void Fire();
};

struct World {
    u8 pad[0x4670];
    V *objs[4];
};

struct Obj {
    u8 pad0[0x18];
    Ent *icons[6];
    Ent *panel;
    u8 pad34[4];
    Ent *a;
    Ent *b;
    Need *f40[6];
    Info *f58[6];
    u8 pad70[4];
    s32 sel;
    u8 pad78[0x68];
    s32 idx;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern World *data_0213e2f4;
extern u8 *data_0213e440;
extern Vec2 data_0213e390[];
extern Anim data_0211f7b4[];
void func_02016708(Ent *, Anim *);
void func_020d5880(s32);
u16 func_020187ec(void *);
s32 func_020666b0(V *);
void func_0206c6c4(Obj *);

void func_0206d004(Obj *o) {
    Ent *t  = o->icons[o->sel];
    Ent *a  = o->a;
    Ent *b  = o->b;
    Vec2 d1 = t->pos - a->pos;
    Vec2 d2 = t->pos - b->pos;
    if (o->f40[o->sel]->Test() && d1.LenSq() <= Fx32(0x100000)) {
        func_020d5880(0x175);
        if (o->sel > -1) {
            if (func_020187ec(*(u8 **) (data_0213e440 + 0xF8) + 0xE0) == 7) {
                o->f40[o->sel]->Use(o->sel);
            }
        } else {
            V *v = data_0213e2f4->objs[o->idx];
            if (func_020666b0(v) && v->Test() && func_020187ec(*(u8 **) (data_0213e440 + 0xF8) + 0xE0) == 7) {
                v->Fire();
            }
        }
    } else if (o->f40[o->sel]->f8 != -1 && o->f58[o->sel]->f10 != -1 && d2.LenSq() <= Fx32(0x100000)) {
        func_020d5880(0x164);
        t->pos = data_0213e390[t->id];
        func_0206c6c4(o);
        return;
    }
    if (o->sel == -1) {
        return;
    }
    t->pos = data_0213e390[t->id];
    s32 r  = o->f40[o->sel]->Test();
    if (r != a->on) {
        a->state = r + 1;
        func_02016708(a, &data_0211f7b4[r + (a->id * 2 + 2)]);
        a->on = r;
    }
    s32 s = 0;
    if (o->f40[o->sel]->f8 != -1 && o->f58[o->sel]->f10 != -1) {
        s = 1;
    }
    if (s != b->on) {
        b->state = s + 1;
        func_02016708(b, &data_0211f7b4[s + (b->id * 2 + 2)]);
        b->on = s;
    }
    o->panel->flags |= 1;
}
}
