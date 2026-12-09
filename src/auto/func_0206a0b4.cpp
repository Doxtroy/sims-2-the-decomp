/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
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
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual s32 f3(s32 a);
};

struct Holder {
    u8 pad[0x130];
    VA *p;
};

struct Spr {
    u32 f0;
    u32 flags;
    u8 pad8[0x48];
    Vec2 pos;
};

struct Self {
    u8 pad0[0x5c];
    Spr *a[4];
    Spr *b[4];
    s32 n;
    s32 timer;
    u8 pad84[0xc];
    s32 h;
    u8 pad94[0x26c];
    Holder **hold;
};

extern "C" {
void func_0206a288(Self *);
s32 func_02051338(s32, s32, s32, s32, s32);
extern Vec2 data_0213e468[];
}

extern "C" void func_0206a0b4(Self *self) {
    s32 i;
    s32 j;
    if (self->n == 0) {
        return;
    }
    if (self->hold == 0 || (*self->hold)->p == 0) {
        func_0206a288(self);
        return;
    }
    if (self->timer != 0) {
        self->timer--;
        if (self->timer == 0) {
            for (i = 0; i < self->n; i++) {
                s32 r = (*self->hold)->p->f3(i);
                self->h =
                    func_02051338(self->h, (data_0213e468[i].x.v >> 12) - 0x66, (data_0213e468[i].y.v >> 12) + 0x10, r, 0);
            }
        }
    }
    Fx32 off = Fx32(self->timer << 12) / Fx32(0x6000) * Fx32(0x78000);
    for (j = 0; j < self->n; j++) {
        self->a[j]->flags |= 1;
        self->a[j]->pos.x = data_0213e468[j].x + off;
        self->a[j]->pos.y = data_0213e468[j].y;
        self->b[j]->flags |= 1;
        self->b[j]->pos.x = data_0213e468[j].x + off;
        self->b[j]->pos.y = data_0213e468[j].y;
    }
}
