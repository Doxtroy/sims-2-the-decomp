/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Brain {
    u8 pad[8];
    s32 n;
    s32 cur;
};

struct Thing {
    u8 pad[0x130];
    Brain *brain;
};

struct Slot {
    u8 pad[0x1a];
    u8 state;
    u8 level;
    s8 score;
    u8 pad1d[7];
    Thing *thing;
    u8 pad28[4];
};

struct Quest {
    u8 pad[0x2c];
    s32 id;
    u16 who;
    u16 place;
    u8 pad34;
    u8 active;
    u8 pad36[2];
    s32 state;
    u16 timer;
    u8 pad3e[0x4c - 0x3e];
};

struct O {
    Slot slots[57];
    u8 pad[0xa0c - 57 * 0x2c];
    Quest quests[10];
    u8 padd04[4];
    u8 dirty;
};

struct World {
    u8 pad[0xf4];
    s32 mode;
    s32 player;
};

static inline s32 Mode(const World *w) {
    return w->mode;
}

struct Game {
    u8 pad[0x70];
    s32 f68;
    u8 pad6c[0x2f60 - 0x6c];
    Money money;
};

struct Engine {
    u8 pad[0xda8];
    u8 *cur;
};

struct Blk {
    s32 w[8];
};

struct MsgS {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 5;
};

struct Msg {
    union {
        MsgS s;
        s32 w[2];
    };
};

extern "C" {
extern Game *data_0213df5c;
extern World *data_0213e0a8;
extern Engine *data_02139a84;
extern s32 data_027e0000;
extern s32 data_0211fcdc[];
void *func_0201e754(Blk *);
void func_02011090(Thing *, s32, s32, s32, s32);
void func_020117d8(Thing *, s32, Blk *, s32);
void func_02018ac4(Blk *);
void func_02001944(s32);
void func_02071e34(u8 *, s32, s32);
void func_02095a98(Brain *, Thing *);
void func_02011080(s32, Thing *, s32);
void func_0204811c(Engine *, s32, s32, s32, s32, s32);
void func_02001914(void);

static inline void Swap(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void SetState(Slot *s, u8 state) {
    Thing *t;
    Brain *b;

    s->state = state;
    t        = s->thing;
    if (t == 0) {
        return;
    }
    b = t->brain;
    if (b == 0) {
        return;
    }
    b->n   = 0;
    b->cur = 0;
    func_02095a98(t->brain, t);
}

static inline void AddScore(Slot *s, s32 n) {
    s32 v;
    u8 *p;

    v = s->score + n;
    if (data_0213df5c->f68 == 2) {
        v += 1;
    }
    if (v < -100) {
        v = -100;
    } else if (v > 100) {
        v = 100;
    }
    s->score = v;
    p        = &s->level;
    *p       = 0;
    while (s->level < 6 && s->score > data_0211fcdc[s->level]) {
        *p = *p + 1;
    }
}

static inline void SendMsg(s32 pl, u8 e, u16 id) {
    Msg m;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.d  = 0x58;
    m.s.f1 = 0;
    m.s.f2 = 1;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    func_0204811c(data_02139a84, 0xe, 1, pl, m.w[0], m.w[1]);
}

void func_0207c260(O *o) {
    u8 i;

    for (i = 0; i < 10; i++) {
        if (o->quests[i].active != 0 && o->quests[i].state == 2 && o->quests[i].place == Mode(data_0213e0a8)) {
            Blk b;
            Thing *t;
            u8 *c;
            u8 *p;

            o->quests[i].active = 0;
            o->dirty            = 1;
            Swap();
            t = o->slots[o->quests[i].who].thing;
            func_0201e754(&b);
            if (t != 0) {
                func_02011090(t, 0, 0, 1, 0);
                func_020117d8(t, 5, &b, 0);
            }
            Swap();
            c = data_02139a84->cur;
            func_02001944(0);
            p = c + 0x24;
            SetState(&o->slots[o->quests[i].who], 5);
            AddScore(&o->slots[o->quests[i].who], 5);
            func_02011080(data_0213e0a8->player, t, 0);
            if (o->quests[i].id == 0x8b8) {
                data_0213df5c->money.Add(150);
                func_02071e34(p, 0x969, 0x973);
                SendMsg(data_0213e0a8->player, o->quests[i].who, 0x933);
            } else if (o->quests[i].id == 0x868) {
                data_0213df5c->money.Add(150);
                func_02071e34(p, 0x96a, 0x973);
                SendMsg(data_0213e0a8->player, o->quests[i].who, 0x928);
            }
            func_02001914();
            func_02018ac4(&b);
            return;
        }
    }
}
}
