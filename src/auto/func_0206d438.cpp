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

struct Need {
    virtual void f0();
    virtual void f1();
    virtual s32 Test();
    s32 f4;
    s32 f8;
};

struct Info {
    u8 pad0[0x10];
    s16 f10;
};

struct Obj {
    u8 pad0[0x18];
    Ent *icons[6];
    u8 pad30[8];
    Ent *a;
    Ent *b;
    Need *f40[6];
    Info *f58[6];
    u8 pad70[4];
    s32 sel;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern Anim data_0211f8f0[];
void func_02016708(Ent *, Anim *);

void func_0206d438(Obj *o) {
    Ent *a = o->a;
    Ent *t = o->icons[o->sel];
    Vec2 d = t->pos - a->pos;
    if (o->f40[o->sel]->Test() && d.LenSq() <= Fx32(0x100000)) {
        if (a->on != 1) {
            a->state = 2;
            func_02016708(a, &data_0211f8f0[a->id * 2 + 3]);
            a->on = 1;
        }
    } else {
        if (a->on != 0) {
            a->state = 1;
            func_02016708(a, &data_0211f8f0[a->id * 2 + 2]);
            a->on = 0;
        }
    }
    Ent *b = o->b;
    d      = t->pos - b->pos;
    if (o->f40[o->sel]->f8 != -1 && o->f58[o->sel]->f10 != -1 && d.LenSq() <= Fx32(0x100000)) {
        if (b->on != 1) {
            b->state = 2;
            func_02016708(b, &data_0211f8f0[b->id * 2 + 3]);
            b->on = 1;
        }
    } else {
        if (b->on != 0) {
            b->state = 1;
            func_02016708(b, &data_0211f8f0[b->id * 2 + 2]);
            b->on = 0;
        }
    }
}
}
