/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
};

static inline Fx32 Div(s32 a, Fx32 b) {
    return Fx32(func_020f59a4(a, b.v));
}

struct Spr {
    virtual void f0();
    virtual void f1();
    u32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
};

struct Slot {
    void *item;
    Spr *spr;
    s32 x;
    s32 y;
    u8 flag;
};

struct Self {
    u8 pad[0xc0];
    Slot a[10];
    Slot b[10];
    u8 pad250[0x2dc - 0x250];
    s32 cur;
    u8 pad2e0[0x2e8 - 0x2e0];
    s32 time;
    u8 pad2ec[0x2f0 - 0x2ec];
    u8 f2f0;
    u8 side;
    u8 pad2f2[0x2f9 - 0x2f2];
    u8 f2f9;
    u8 pad2fa[0x384 - 0x2fa];
    Spr *spr[8];
    Slot *Slots() {
        Slot *t = a;
        if (side == 1) {
            t = b;
        }
        return t;
    }
};

extern "C" {
extern u8 data_0212f460[];
void *func_020468a0(s32, s32, s32);
Spr *func_020170bc(void *, s32);
void func_02049b14(Spr *, s32);
void func_02016700(Spr *, void *);
void func_0201689c(Spr *, s32);
void func_020d54a8(s32);

void func_02006d70(Self *o) {
    void *p;
    Slot *t;
    u8 i;

    if (o->time == 10) {
        if (o->cur == -1) {
            o->cur = 0;
        }
        t = o->Slots();
        if (t[o->cur].spr != NULL) {
            p = func_020468a0(0x74, 0, 4);
            if (p != NULL) {
                p = func_020170bc(p, 0);
            }
            o->spr[o->cur] = (Spr *) p;
            func_02049b14(o->spr[o->cur], 5);
            func_02016700(o->spr[o->cur], data_0212f460);
            if (o->f2f9 == 0) {
                func_0201689c(o->spr[o->cur], 0);
            } else {
                func_0201689c(o->spr[o->cur], 1);
            }
            s32 x              = t[o->cur].x;
            s32 y              = t[o->cur].y;
            o->spr[o->cur]->x  = Fx32(0x6c000);
            o->spr[o->cur]->y  = Fx32(0x5000);
            o->spr[o->cur]->vx = Div(o->spr[o->cur]->x.v - x, Fx32(o->time << 12));
            o->spr[o->cur]->vy = Div(o->spr[o->cur]->y.v - y, Fx32(o->time << 12));
        }
    }
    if (o->time > 0) {
        for (i = 0; i < 8; i++) {
            if (o->spr[i] != NULL) {
                o->spr[i]->x -= o->spr[i]->vx;
                o->spr[i]->y -= o->spr[i]->vy;
            }
        }
        o->time--;
        return;
    }
    if (o->cur < 8) {
        o->time = 10;
        t       = o->Slots();
        if (o->spr[o->cur] != NULL) {
            if (o->spr[o->cur] != NULL) {
                o->spr[o->cur]->f1();
            }
            o->spr[o->cur] = 0;
        }
        if (t[o->cur].spr != NULL) {
            t[o->cur].spr->flags |= 1;
        }
        func_020d54a8(0x122);
        o->cur++;
        return;
    }
    t = o->Slots();
    if (t[o->cur].spr != NULL) {
        t[o->cur].spr->flags |= 1;
    }
    if (o->spr[o->cur] != NULL) {
        if (o->spr[o->cur] != NULL) {
            o->spr[o->cur]->f1();
        }
        o->spr[o->cur] = 0;
    }
    o->f2f0 = 0;
    o->cur  = -1;
}
}
