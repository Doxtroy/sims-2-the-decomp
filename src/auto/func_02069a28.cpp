/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(const Fx32 &b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct VObj {
    virtual void f0();
    virtual void f1();
};

struct Item {
    void *ent;
    s32 state;
    s32 nextState;
    Fx32 pos;
    VObj *obj;
};

struct Node {
    Item *data;
    Node *next;
    Node *prev;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void Add(Item *);
    virtual void f3();
    virtual void f4();
    virtual void AddFront(Item *);
    virtual void f6();
    virtual void Clear();
    u8 pad[0x30];
};

struct Slot {
    void *ent;
    s32 x4;
    Fx32 pos;
    u8 next;
};

struct Obj {
    u8 pad[0x94];
    Slot slots[32];
    u8 count;
    u8 head;
    u8 cur;
    List list;
    List list2;
    Item *x300;
    Item *x304;
    u8 pad2[8];
    u8 x310;
};

extern "C" {
extern Fx32 data_027e111c;
Node *func_0204561c(List *);
Node *func_02045614(List *);
s32 func_0204560c(List *);
void func_02046844(void *);
void func_020d59bc(s32);
void *func_0204688c(u32, s32, s32);

void func_02069a28(Obj *self) {
    Node *n;
    Item *it;
    void *ent;
    s32 i;

    if (self->count == 0) {
        return;
    }
    ent = self->slots[self->cur].ent;
    for (n = func_0204561c(&self->list); n != 0; n = n->next) {
        if (n->data->ent == ent) {
            break;
        }
    }
    if (n == 0) {
        Node *m;
        for (m = func_0204561c(&self->list); m != 0; m = m->next) {
            Item *d = m->data;
            if (d != 0) {
                VObj *o = d->obj;
                if (o != 0) {
                    if (o != 0) {
                        o->f1();
                    }
                }
                func_02046844(d);
            }
        }
        self->list.Clear();
        self->x310 = 1;
        func_020d59bc(0x169);
        it = (Item *) func_0204688c(0x14, 0, 4);
        if (it != 0) {
            it->ent       = ent;
            it->state     = 0;
            it->nextState = 6;
            it->pos.v     = 0;
            it->obj       = 0;
        }
        self->list.Add(it);
        n          = func_0204561c(&self->list);
        self->x304 = 0;
    }
    if (n->data->state != 2) {
        self->x300 = n->data;
    } else {
        self->x300 = 0;
    }
    if (self->x300 != 0 && self->x300 != self->x304 && self->x310 == 0) {
        func_020d59bc(0x16a);
    }
    i         = self->cur;
    Fx32 base = self->slots[i].pos;
    self->list2.Clear();
    while (1) {
        i = self->slots[i].next;
        if (i == 0xff) {
            i = self->head;
        }
        if (i == self->cur) {
            break;
        }
        if (func_0204560c(&self->list) + func_0204560c(&self->list2) >= 9) {
            break;
        }
        Slot *s   = &self->slots[i];
        s32 found = 0;
        Node *k;
        for (k = func_0204561c(&self->list); k != 0; k = k->next) {
            if (k->data->ent == s->ent) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            Fx32 d    = s->pos - base;
            Item *it2 = (Item *) func_0204688c(0x14, 0, 4);
            if (it2 != 0) {
                it2->ent       = s->ent;
                it2->state     = 0;
                it2->nextState = 6;
                it2->pos.v     = 0;
                it2->obj       = 0;
            }
            if (d >= Fx32(0) && d < data_027e111c) {
                self->list.Add(it2);
            } else {
                self->list2.Add(it2);
            }
        }
    }
    for (n = func_02045614(&self->list2); n != 0; n = n->prev) {
        self->list.AddFront(n->data);
    }
}
}
