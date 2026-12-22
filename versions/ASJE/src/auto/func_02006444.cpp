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
};

struct Item {
    u16 id;
};

struct Spr {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x50 - 4];
    Fx32 x;
    Fx32 y;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void Add(Item *it);
    virtual void Remove(Item *it);
    u8 pad4[0x34 - 4];
};

struct Slot {
    Item *item;
    Spr *spr;
    s32 x;
    s32 y;
    u8 flag;
};

struct Self {
    u8 pad[0x24];
    List l24;
    List l58;
    List l8c;
    Slot a[10];
    Slot b[10];
    u8 pad250[0x2e4 - 0x250];
    s32 score;
    u8 pad2e8[0x3a4 - 0x2e8];
    Spr *spr;
};

extern "C" {
extern u8 data_02117688[];
s32 func_02045594(List *l);
Item **func_020454f8(List *l, s32 i);
Item **func_0204559c(List *l);
void *func_02046814(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049a88(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);

void func_02006444(Self *o, u16 id) {
    u8 i;
    Item *it;
    u8 j;
    void *p;
    Item *last;

    for (i = 0; i < 10; i++) {
        if (o->a[i].item != NULL && id == o->a[i].item->id) {
            o->l8c.Add(o->a[i].item);
            if (o->a[i].spr != NULL) {
                if (o->a[i].spr != NULL) {
                    o->a[i].spr->f1();
                }
            }
            o->a[i].item = 0;
            o->a[i].spr  = 0;
            o->a[i].flag = 0;
            o->score += 5;
        }
        if (o->b[i].item != NULL && id == o->b[i].item->id) {
            o->l8c.Add(o->b[i].item);
            if (o->b[i].spr != NULL) {
                if (o->b[i].spr != NULL) {
                    o->b[i].spr->f1();
                }
            }
            o->b[i].item = 0;
            o->b[i].spr  = 0;
            o->b[i].flag = 0;
            o->score += 5;
        }
    }
    for (j = 0; j < func_02045594(&o->l24); j++) {
        it = *func_020454f8(&o->l24, j);
        if (it->id == id) {
            o->score += 5;
            o->l24.Remove(it);
            o->l8c.Add(it);
            j--;
        }
    }
    for (i = 0; i < func_02045594(&o->l58); i++) {
        it = *func_020454f8(&o->l58, i);
        if (it->id == id) {
            o->score += 5;
            o->l58.Remove(it);
            o->l8c.Add(it);
            i--;
        }
    }
    if (o->spr != NULL) {
        if (o->spr != NULL) {
            o->spr->f1();
        }
        o->spr = 0;
    }
    if (func_0204559c(&o->l58) == NULL) {
        return;
    }
    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->spr = (Spr *) p;
    last   = *func_0204559c(&o->l58);
    if (last == NULL) {
        return;
    }
    if (last->id >= 9 && last->id <= 0x10) {
        func_02049a88(o->spr, 2);
    } else {
        func_02049a88(o->spr, 1);
    }
    func_02016708(o->spr, data_02117688 + last->id * 8);
    func_020168a4(o->spr, 1);
    o->spr->x = Fx32(0xd0000);
    o->spr->y = Fx32(0x5000);
}
}
