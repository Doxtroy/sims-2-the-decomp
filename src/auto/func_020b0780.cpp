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
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
};

struct Move {
    u8 cost;
    u8 cost2;
    u16 anim;
    u16 hit;
    u16 hit2;
    u8 snd;
    u8 snd2;
    u8 pad[2];
};

struct Snd {
    u16 id;
    u16 delay;
};

struct Slot {
    u8 pad[0x1a];
    u8 kind;
};

struct Thing {
    u8 pad[0xa];
    u16 id;
    u8 padc[0x214 - 0xc];
    u8 f214[4];
};

struct Range {
    u8 lo;
    u8 hi;
};

struct Six {
    u8 v[3][2];
};

struct Game {
    u8 pad[0x5e];
    u8 f5e;
};

struct St {
    u8 pad[0x18];
    s32 mode;
    Thing *a;
    Thing *b;
    u8 pad24[0x98 - 0x24];
    void *bar;
    u8 bar2[0xb8 - 0x9c];
    Move *moves;
    Slot *slot;
    u8 padc0[4];
    s32 cur;
    s32 last;
    s32 wait;
    u8 fd0;
    u8 fd1;
    u8 fd2;
    u8 fd3;
    Fx32 hp;
    Fx32 hpMax;
    Fx32 hp2;
    Fx32 hp2Max;
    u16 ids[8];
    u16 delays[8];
};

extern "C" {
extern Game *data_0213e434;
extern Range data_02125e90[];
extern Range data_02125e88[];
extern Six data_02134fc4;
Snd *func_020826f0(Slot *, s32, s32);
void func_02088610(void *, void *, s32, s32, s32);
void func_02011090(void *, s32, s32, s32, s32);
void func_02072d00(void *, Fx32, s32);
s32 func_0200e1ac(void *, s32);
s32 func_0200aac4(void *, s32);
s32 func_0204cbb4(s32, s32);
s32 func_0204ca70(s32);

static inline void Queue(St *o, u16 id, u16 delay) {
    s32 i;
    if (id == 0x2a0) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (o->delays[i] == 0) {
            if (id < 0x2a0) {
                o->ids[i]    = id;
                o->delays[i] = delay + 1;
            }
            break;
        }
    }
}

void func_020b0780(St *o, s32 mode) {
    Move *m;
    Snd *s;

    o->mode = mode;
    switch (mode) {
        case 0:
            break;
        case 1:
            break;
        case 5:
            m = &o->moves[o->cur];
            s = func_020826f0(o->slot, o->slot->kind * 3 + o->cur, 2);
            func_02088610(o->b->f214, o->b, 3, 0, 0x24);
            if (m->hit == 0xd8 && o->b->id == 5) {
                func_02011090(o->a, 0xaf, 0, 1, 0);
            } else {
                func_02011090(o->a, m->hit, 0, 1, 0);
            }
            func_02011090(o->b, m->anim + 2, 0, 1, 0);
            o->hp2 -= Fx32((m->cost + data_0213e434->f5e) << 12);
            func_02072d00(o->bar2, o->hp2 / o->hp2Max, 1);
            Queue(o, s->id, s->delay);
            Queue(o, func_0200e1ac(o->a, m->snd), 0);
            o->fd0 &= ~3;
            return;
        case 6:
            m = &o->moves[o->cur];
            s = func_020826f0(o->slot, o->slot->kind * 3 + o->cur, 3);
            func_02088610(o->b->f214, o->b, 3, 1, 0x24);
            func_02011090(o->b, m->anim + 3, 0, 1, 0);
            func_02011090(o->a, m->hit2, 0, 1, 0);
            o->hp -= Fx32(m->cost2 << 12);
            func_02072d00(o->bar, o->hp / o->hpMax, 1);
            Queue(o, s->id, s->delay);
            Queue(o, func_0200e1ac(o->a, m->snd2), 0);
            o->fd0 &= ~3;
            return;
        case 2:
            o->cur = 3;
            func_02011090(o->b, func_0200aac4(o->b, 1), 0, 1, 0);
            o->wait = func_0204cbb4(data_02125e90[o->fd2].lo, data_02125e90[o->fd2].hi);
            return;
        case 3:
            func_02011090(o->b, func_0200aac4(o->b, func_0204ca70(1) + 2), 0, 1, 0);
            return;
        case 4: {
            Six t   = data_02134fc4;
            o->cur  = t.v[o->last][func_0204ca70(1)];
            o->last = o->cur;
            s32 k   = o->slot->kind * 3;
            s       = func_020826f0(o->slot, k + o->cur, 0);
            Queue(o, s->id, s->delay);
            func_02011090(o->b, o->moves[o->cur].anim, 0, 1, 0);
            o->wait = func_0204cbb4(data_02125e88[o->fd2].lo, data_02125e88[o->fd2].hi);
            break;
        }
        case 7:
            break;
    }
}
}
