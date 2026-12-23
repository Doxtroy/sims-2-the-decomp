/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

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
    return Fx32(func_020f5eb8(a, b.v));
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
    u8 pad[0x24];
    u8 src[0xc0 - 0x24];
    Slot a[10];
    Slot b[10];
    u8 pad250[0x2e8 - 0x250];
    s32 time;
    u8 pad2ec[0x2f0 - 0x2ec];
    u8 f2f0;
    u8 side;
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
    u8 pad2f5[0x384 - 0x2f5];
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
extern u8 data_0212f960[];
void *func_0204688c(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049b00(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
void func_020d59bc(s32);
u8 func_02008ca0(Self *, void *, Slot *, s32, u8);

void func_020068f4(Self *o) {
    void *p;
    s32 y;
    s32 x;
    u8 j;
    Slot *t;
    Slot *ts;
    u8 i;
    s8 idx[2];
    s32 show;

    if (o->time == 10) {
        func_020d59bc(0x121);
        ts = o->a;
        if (o->side == 1) {
            ts = o->b;
        }
        idx[0] = -1;
        idx[1] = -1;
        for (i = 0; i < 10; i++) {
            if (ts[i].spr == NULL) {
                if (idx[0] == -1) {
                    idx[0] = i;
                } else {
                    idx[1] = i;
                    break;
                }
            }
        }
        show = 0;
        if ((o->side == 0 && o->f2f4 == 0) || (o->side == 0 && o->f2f4 == 1)) {
            t = o->a;
            func_02008ca0(o, o->src, t, 1, 1);
            func_02008ca0(o, o->src, t, 1, 1);
            show = 1;
        } else if (o->f2f2 == 1 || (o->side == 1 && o->f2f4 == 2)) {
            t = o->b;
            func_02008ca0(o, o->src, t, 1, 1);
            func_02008ca0(o, o->src, t, 1, 1);
            show = 1;
        } else if (o->side == 0 && o->f2f4 == 2) {
            t = o->a;
            func_02008ca0(o, o->src, t, 0, 1);
            func_02008ca0(o, o->src, t, 0, 1);
        } else {
            t = o->b;
            func_02008ca0(o, o->src, t, 0, 1);
            func_02008ca0(o, o->src, t, 0, 1);
        }
        o->spr[0] = 0;
        o->spr[1] = 0;
        if (show) {
            for (j = 0; j < 2; j++) {
                if (idx[j] != -1 && t[idx[j]].spr != NULL) {
                    t[idx[j]].spr->flags &= ~1;
                    p = func_0204688c(0x74, 0, 4);
                    if (p != NULL) {
                        p = func_020170c4(p, 0);
                    }
                    o->spr[j] = (Spr *) p;
                    func_02049b00(o->spr[j], 5);
                    func_02016708(o->spr[j], data_0212f960);
                    func_020168a4(o->spr[j], 0);
                    x             = t[idx[j]].x;
                    y             = t[idx[j]].y;
                    o->spr[j]->x  = Fx32(0x6c000);
                    o->spr[j]->y  = Fx32(0x5000);
                    o->spr[j]->vx = Div(o->spr[j]->x.v - x, Fx32(o->time << 12));
                    o->spr[j]->vy = Div(o->spr[j]->y.v - y, Fx32(o->time << 12));
                }
            }
        }
    }
    if (o->time > 0) {
        if (o->spr[0] != NULL) {
            o->spr[0]->x -= o->spr[0]->vx;
            o->spr[0]->y -= o->spr[0]->vy;
            if (o->spr[1] != NULL) {
                o->spr[1]->x -= o->spr[1]->vx;
                o->spr[1]->y -= o->spr[1]->vy;
            }
        }
        o->time--;
        return;
    }
    t = o->Slots();
    for (i = 0; i < 10; i++) {
        if (t[i].spr != NULL) {
            t[i].spr->flags |= 1;
        }
    }
    if (o->spr[0] != NULL) {
        if (o->spr[0] != NULL) {
            o->spr[0]->f1();
        }
        o->spr[0] = 0;
    }
    if (o->spr[1] != NULL) {
        if (o->spr[1] != NULL) {
            o->spr[1]->f1();
        }
        o->spr[1] = 0;
    }
    o->f2f0 = 1;
}
}
