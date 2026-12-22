/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator>(const Fx32 &b) const {
        return v > b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(const Vec3 &b) {
        Set(b.x, b.y, b.z);
    }
    Vec3 &operator=(const Vec3 &b) {
        Set(b.x, b.y, b.z);
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x.v - b.x.v, (y - b.y).v, (z - b.z).v);
    }
};

struct Ent {
    u8 pad[0x78];
    Vec3 pos;
};

struct VObj {
    virtual void f0();
    virtual void f1();
};

struct Item {
    Ent *ent;
    s32 state;
    s32 timer;
    Fx32 xc;
    VObj *obj;
};

struct Node {
    Item *item;
    Node *next;
    Node *prev;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void Add(Item *);
    virtual void Remove(Item *);
    u8 pad[0x30];
};

struct Slot {
    Ent *ent;
    Fx32 dist;
    Fx32 pos;
    u8 next;
};

struct NearList {
    Slot slots[32];
    u8 count;
    u8 head;
    u8 cur;
};

struct Ctx {
    u8 pad[0x6c];
    s32 mode;
};

struct World {
    u8 pad[0xf8];
    Ent *player;
};

struct Pad {
    u16 held;
    u16 trg;
};

struct Obj {
    u8 pad0[0xc];
    Ctx *ctx;
    u8 pad10[0x84];
    NearList near;
    List list;
    List list2;
    Item *cur;
    Item *prev;
    Item *x308;
    Item *x30c;
    u8 x310;
    u8 dirty;
    u8 pad312[0xa];
    u8 x31c;
};

extern "C" {
extern s32 data_027e0000;
extern World *data_0213e580;
extern Pad *data_02139e8c;
Node *func_0204561c(List *);
Fx32 func_01ffc1ac(const Vec3 *v, s32 sh);
void func_02046844(void *);
void func_02086240(World *, Ent *, Fx32, NearList *);
void func_0208695c(World *, Ent *, Fx32, NearList *, s32, s32);
Item *func_0206addc(Obj *, Node *);
void func_02069a28(Obj *);
void func_020697bc(Obj *);
void func_02069654(Obj *);
}

/* Switches the current engine (0 or 1). */
static inline void Flip() {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

/* Rebuilds the list of nearby entities and drops the entries that are too far from the player. */
extern "C" void func_02069d28(Obj *self) {
    s32 pressed = self->x31c == 0;
    if (pressed) {
        pressed = self->ctx->mode == 0;
    }
    if (pressed) {
        u16 trg = data_02139e8c->trg;
        pressed = (trg & 0x40) ? 1 : 0;
        if (!pressed) {
            pressed = (trg & 0x80) ? 1 : 0;
        }
        if (!pressed) {
            pressed = (trg & 0x20) ? 1 : 0;
        }
        if (!pressed) {
            pressed = (trg & 0x10) ? 1 : 0;
        }
    }
    if (pressed || self->dirty != 0) {
        Flip();
        func_02086240(data_0213e580, data_0213e580->player, Fx32(0x12000), &self->near);
        Flip();
    } else {
        Flip();
        func_0208695c(data_0213e580, data_0213e580->player, Fx32(0x12000), &self->near, -1, -1);
        Flip();
    }
    self->prev = self->cur;
    self->x310 = 0;
    if (self->ctx->mode != 1) {
        Vec3 pos = data_0213e580->player->pos;
        Node *n;
        for (n = func_0204561c(&self->list); n != 0; n = n->next) {
            Item *it = n->item;
            Vec3 d;
            Fx32 len = func_01ffc1ac(&(d = it->ent->pos - pos), 1);
            if (it->state == 1 && len > Fx32(0xc8000)) {
                it->state = 2;
                it->timer = 6;
                if (it == self->cur) {
                    self->cur = func_0206addc(self, n);
                }
            }
            if (it->timer != 0) {
                it->timer--;
                if (it->timer == 0) {
                    if (it->state == 2) {
                        Node *prev = n->prev;
                        self->list.Remove(it);
                        if (it != 0) {
                            VObj *o = it->obj;
                            if (o != 0) {
                                if (o != 0) {
                                    o->f1();
                                }
                            }
                            func_02046844(it);
                        }
                        n = prev;
                        if (n == 0) {
                            n = func_0204561c(&self->list);
                        }
                        if (n == 0) {
                            break;
                        }
                    } else {
                        it->state = 1;
                    }
                }
            }
        }
    }
    if (pressed || self->dirty != 0) {
        func_02069a28(self);
    }
    self->dirty = 0;
    func_020697bc(self);
    func_02069654(self);
}
