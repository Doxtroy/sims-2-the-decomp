/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f59a4(s32, s32);
s32 func_020f57ac(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Anim {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void *f7();
};

struct Ent {
    u8 pad[0x130];
    Anim *x130;
};

struct Obj;
struct Icon;

struct Item {
    Ent *ent;
    s32 mode;
    s32 n;
    Fx32 pos;
    Icon *icon;
};

struct Icon {
    void *vt;
    u32 flags;
    u8 pad8[8];
    u32 x10;
    u32 x14;
    u8 pad18[0x50 - 0x18];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x90 - 0x58];
    Obj *owner;
    Item *item;
};

struct IdQueue {
    s32 ids[9];
    s32 head;
    s32 count;
    s32 Pop() {
        s32 i  = head;
        s32 *p = &ids[i];
        count--;
        head = func_020f57ac(head + 1, 9);
        return *p;
    }
};

struct Obj {
    u8 pad[0x18];
    IdQueue ids;
    u8 pad2[0x310 - 0x44];
    u8 x310;
};

extern "C" {
extern u8 data_02131d30[];
Icon *func_020468a0(s32, s32, s32);
void func_02017760(Icon *, u16);
void *func_0208aeec(s32);
void func_02016700(Icon *, void *);
void func_02017378(Icon *, Fx32, Fx32, Fx32, Fx32);
}

static inline void Init(Icon *e, Obj *self, Item *it, s32 id) {
    func_02017760(e, (u16) id);
    e->vt    = data_02131d30;
    e->owner = self;
    e->item  = it;
    e->x14   = (e->x14 & ~0xf000) | ((((u16) id + 7) & 0xf) << 12);
    e->x14   = (e->x14 & ~0xc00) | 0x800;
    e->x10 &= ~0xc00;
    e->x10 &= ~0x2000;
    if (e->item->ent->x130 == 0) {
        func_02016700(e, func_0208aeec(2));
    } else {
        func_02016700(e, e->item->ent->x130->f7());
    }
    func_02017378(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
    e->flags |= 1;
}

extern "C" void func_020691fc(Obj *self, Item *it) {
    Icon *e;
    Fx32 x = it->pos + Fx32(0x58000);

    if (x < Fx32(0x58000) - Fx32(0x22000) * Fx32(0x2000) || x > Fx32(0x58000) + Fx32(0x22000) * Fx32(0x2000)) {
        if (it->icon != 0) {
            it->icon->flags &= ~1;
        }
        return;
    }
    if (self->x310 != 0) {
        return;
    }
    if (it->icon == 0) {
        e = func_020468a0(0x98, 0, 4);
        if (e != 0) {
            Init(e, self, it, self->ids.Pop());
        }
        it->icon = e;
    } else {
        it->icon->flags |= 1;
    }
    it->icon->x.v = x.v;
    switch (it->mode) {
        case 1:
            it->icon->y = Fx32(0xa7000);
            break;
        case 0:
            it->icon->y = Fx32(0xa7000) - Fx32(it->n << 12) / Fx32(0x6000) * Fx32(0x22000);
            break;
        case 2:
            it->icon->y = Fx32(0xa7000) + Fx32((6 - it->n) << 12) / Fx32(0x6000) * Fx32(0x22000);
            break;
    }
}
