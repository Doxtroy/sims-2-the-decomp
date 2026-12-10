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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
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
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Item {
    s32 a;
    s32 mode;
    s32 n;
    Fx32 xc;
};

struct Node {
    Item *item;
    Node *next;
    Node *prev;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual Node *f6(Item *it);
};

struct Obj {
    u8 pad[0x298];
    List list;
    u8 pad2[0x300 - 0x29c];
    Item *x300;
    u8 pad3[4];
    Item *x308;
    Item *x30c;
};

extern "C" {
Fx32 func_02069550(Obj *self, Item *it);
}

extern "C" void func_020697bc(Obj *self) {
    Node *cur;
    Node *n;
    if (self->x300 == 0) {
        return;
    }
    cur = self->list.f6(self->x300);
    if (cur == 0) {
        self->x300 = 0;
        return;
    }
    Fx32 x = self->x300->xc;
    if (x.v != 0) {
        Fx32 d = x > Fx32(0) ? Fx32(-0x1000) : Fx32(0x1000);
        self->x300->xc += d * Fx32(0x3000);
        if (d * self->x300->xc > Fx32(0)) {
            self->x300->xc = Fx32(0);
        }
    }
    Fx32 pos = self->x300->xc + func_02069550(self, self->x300);
    for (n = cur->next; n != 0; n = n->next) {
        Item *it = n->item;
        it->xc   = pos;
        pos += func_02069550(self, it);
    }
    pos = self->x300->xc - func_02069550(self, self->x300);
    for (n = cur->prev; n != 0; n = n->prev) {
        Item *it = n->item;
        it->xc   = pos;
        pos -= func_02069550(self, it);
    }
    if (cur->next != 0) {
        self->x308 = cur->next->item;
        if (self->x308->mode == 2) {
            self->x308 = 0;
        }
    } else {
        self->x308 = 0;
    }
    if (cur->prev != 0) {
        self->x30c = cur->prev->item;
        if (self->x30c->mode == 2) {
            self->x30c = 0;
        }
    } else {
        self->x30c = 0;
    }
}
