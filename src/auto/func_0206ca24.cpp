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
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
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
};

struct Ent {
    u8 pad0[0xA];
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
    virtual void Fire();
};

struct World {
    u8 pad[0x4670];
    V *objs[4];
};

struct Flags {
    u32 f0;
    u32 f4;
};

struct Obj {
    u8 pad0[0x34];
    Flags *flags;
    Ent *a;
    u8 pad3c[0x98];
    Ent *ents[3];
    s32 idx;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern World *data_0213e434;
extern u8 *data_0213e580;
extern Vec2 data_0213e498[];
extern Anim data_0211f8f0[];
void func_02016708(Ent *, Anim *);
u16 func_020187ec(void *);

void func_0206ca24(Obj *o) {
    Ent *b = o->ents[o->idx];
    Ent *a = o->a;
    Vec2 d = b->pos - a->pos;
    s32 r;
    if (data_0213e434->objs[o->idx]->Test()) {
        if (d.LenSq() <= Fx32(0x100000) && func_020187ec(*(u8 **) (data_0213e580 + 0xF8) + 0xE0) == 7) {
            data_0213e434->objs[o->idx]->Fire();
        }
    }
    b->pos = data_0213e498[o->idx];
    r      = data_0213e434->objs[o->idx]->Test();
    if (r != a->on) {
        a->state = r + 1;
        func_02016708(a, &data_0211f8f0[r + (a->id * 2 + 2)]);
        a->on = r;
    }
    o->flags->f4 |= 1;
}
}
