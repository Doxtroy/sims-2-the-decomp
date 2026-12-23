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

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Brain {
    u8 pad[8];
    s32 n;
    s32 cur;
};

struct Sim {
    u8 pad0[0xa];
    u16 id;
    u8 padc[0x130 - 0xc];
    Brain *brain;
};

struct Slot {
    u8 pad[0x1a];
    u8 state;
    u8 level;
    s8 score;
    u8 pad1d[7];
    Sim *sim;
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
    Sim *sim;
};

static inline s32 Mode(const World *w) {
    return w->mode;
}

struct Game {
    u32 flags;
    u8 pad4[0x68 - 4];
    s32 f68;
};

struct Engine {
    u8 pad[0xda8];
    u8 *cur;
};

struct MsgStop {
    u8 base[0x10];
    u8 rest[0x1c - 0x10];
};

struct MsgAnim {
    u8 base[0x20];
    Sim *target;
    u8 pad24[0x30 - 0x24];
    u16 anim;
    u8 pad32[5];
    u8 b37;
    u8 rest[0x3c - 0x38];
};

struct MsgMove {
    u8 base[0x10];
    Vec3 pos;
    Sim *target;
    u8 pad20[4];
    Fx32 speed;
    u8 pad28[0x31 - 0x28];
    u8 b31;
    u8 rest[0x34 - 0x32];
};

struct TextS {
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

struct Text {
    union {
        TextS s;
        s32 w[2];
    };
};

struct MsgSend {
    u8 base[0x10];
    s32 kind;
    s32 f14;
    Sim *target;
    s32 w0;
    s32 w1;
    u8 rest[0x38 - 0x24];
};

struct MsgFace {
    u8 base[0x28];
    Sim *from;
    Sim *to;
};

extern "C" {
extern Game *data_0213e434;
extern World *data_0213e580;
extern Engine *data_02139fa4;
extern s32 data_027e0000;
extern s32 data_021201b0[];
void *func_0201e774(MsgStop *);
void func_02011090(Sim *, s32, s32, s32, s32);
void func_020117d8(Sim *, s32, void *, s32);
void func_020117e8(Sim *, s32, void *, s32);
Sim *func_02087268(World *, s32, s32);
void func_0201d124(MsgAnim *);
void func_0201ca08(MsgMove *);
void func_0202751c(MsgSend *);
void func_02019cdc(MsgFace *);
void func_02018acc(void *);
void func_02001944(s32);
void func_02071e44(u8 *, s32, s32);
void func_02095cac(Brain *, Sim *);
void func_02001914(void);

static inline void Swap(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void SetState(Slot *s, u8 state) {
    Sim *t;
    Brain *b;

    s->state = state;
    t        = s->sim;
    if (t == 0) {
        return;
    }
    b = t->brain;
    if (b == 0) {
        return;
    }
    b->n   = 0;
    b->cur = 0;
    func_02095cac(t->brain, t);
}

static inline void AddScore(Slot *s, s32 n) {
    s32 v;
    u8 *p;

    v = s->score + n;
    if (data_0213e434->f68 == 2) {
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
    while (s->level < 6 && s->score > data_021201b0[s->level]) {
        *p = *p + 1;
    }
}

static inline void SetText(MsgSend *msg, Sim *t, u16 id) {
    Text m;
    m.s.a   = id;
    m.s.b   = 0;
    m.s.c   = 0;
    msg->w0 = m.w[0];
    m.s.e   = t->id;
    m.s.d   = 0x58;
    m.s.f0  = 0;
    m.s.f1  = 0;
    m.s.f2  = 1;
    msg->w1 = m.w[1];
}

void func_0207c7d4(O *o) {
    u8 i;

    for (i = 0; i < 10; i++) {
        if (o->quests[i].active != 0 && o->quests[i].state == 4 && o->quests[i].place == Mode(data_0213e580)) {
            MsgStop stop;
            MsgAnim anim;
            MsgMove move;
            MsgSend send;
            MsgFace face;
            Sim *t;
            Sim *spot;
            u8 *c;

            o->quests[i].active = 0;
            o->dirty            = 1;
            Swap();
            t = o->slots[o->quests[i].who].sim;
            func_0201e774(&stop);
            if (t != 0) {
                func_02011090(t, 0, 0, 1, 0);
                func_020117d8(t, 5, &stop, 0);
            }
            spot = func_02087268(data_0213e580, 0xb, 1);
            func_0201d124(&anim);
            func_0201ca08(&move);
            func_0202751c(&send);
            send.kind = 0xe;
            SetText(&send, t, 0x927);
            send.target = data_0213e580->sim;
            send.f14    = 1;
            func_020117e8(t, 0x37, &send, 0);
            func_02019cdc(&face);
            face.from = t;
            face.to   = data_0213e580->sim;
            func_020117e8(t, 0x10, &face, 0);
            anim.target = spot;
            anim.anim   = 0x87;
            anim.b37    = 1;
            func_020117e8(t, 3, &anim, 0);
            move.target = data_0213e580->sim;
            move.speed  = Fx32(0x8000);
            func_020117e8(t, 0x1b, &move, 0);
            func_020117e8(t, 3, &anim, 0);
            move.target = 0;
            move.speed  = Fx32(0x1000);
            move.b31    = 1;
            move.pos    = Vec3(-0x4000, 0x1000, -0x11000);
            func_020117e8(t, 0x1b, &move, 0);
            move.pos = Vec3(-0x2000, 0x1000, -0x11000);
            func_020117e8(t, 0x1b, &move, 0);
            data_0213e434->flags |= 0x80;
            anim.b37 = 0;
            func_020117e8(t, 3, &anim, 0);
            func_02011090(data_0213e580->sim, 0, 0, 1, 0);
            Swap();
            c = data_02139fa4->cur;
            func_02001944(0);
            func_02071e44(c + 0x24, 0x968, 0x973);
            SetState(&o->slots[o->quests[i].who], 5);
            AddScore(&o->slots[o->quests[i].who], 5);
            func_02001914();
            func_02018acc(&face);
            func_02018acc(&send);
            func_02018acc(&move);
            func_02018acc(&anim);
            func_02018acc(&stop);
            return;
        }
    }
}
}
