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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Queue {
    u8 unk_00[8];
    s32 head;
    s32 tail;
};

struct Thing {
    u8 unk_00[0xa];
    u16 id;
    u16 kind;
    u8 unk_0e[0x78 - 0xe];
    Vec3 pos;
    u8 unk_84[0x128 - 0x84];
    u8 events[8];
    Queue *queue;
};

struct Node {
    Thing *thing;
    Node *next;
};

struct List {
    u8 unk_00[0x34];
};

struct Pref {
    u8 unk_00[8];
    u8 kind;
    u8 unk_09;
    u8 any;
    u8 unk_0b[9];
};

struct World {
    u8 unk_00[0xf8];
    Thing *player;
};

extern "C" {
Node *func_020455a4(void *);
s32 func_02073344(void *);
void func_02018af8(void *, s32, s32, s32);
void func_02095be4(Queue *, Thing *);
Fx32 func_01ffc22c(const Vec3 &);
s32 func_0204c9f8(s32);
extern s32 data_027e0000;
extern List data_027e0014[];
extern Pref data_02121808[];
extern World *data_0213e440;
}

struct Ent {
    s32 time;
    u8 unk_04[0xc];
    s32 state;
    u8 unk_14[4];
    u16 type;
    u8 mood;
    u8 unk_1b[9];
    Thing *thing;
    u8 flags;
    u8 unk_29[3];

    /* inlined copy of func_020828ac */
    void SetMood(u8 m, s32 notify) {
        u8 old   = mood;
        mood     = m;
        Thing *t = thing;
        if (t == 0) {
            return;
        }
        if (notify == 1 && (mood != 0 || old != 5)) {
            func_02018af8(t->events, 0x5f, mood, 2);
        }
        Queue *q = t->queue;
        if (q == 0) {
            return;
        }
        q->head = 0;
        q->tail = 0;
        func_02095be4(t->queue, t);
    }

    s32 LikesPlayer() {
        s32 x = 1;
        u16 k = data_0213e440->player->id;
        if (k == 0x3a || k == 0x3c) {
            x = 0;
        }
        Pref *p = &data_02121808[type];
        u8 any  = p->any;
        u8 kind = p->kind;
        if (x == kind || any == 0xff) {
            return 0;
        }
        return 1;
    }
};

struct Town {
    Ent ents[57];
};

struct G {
    u8 unk_00[0x21dc];
    Town town;
    u8 unk_2ba8[0x41f8 - 0x2ba8];
    u8 phase[0x480c - 0x41f8];
    s32 now;
};

extern "C" {
extern G *data_0213e2f4;

/* Spreads moods between visitors that stand close to each other. */
void func_0207df4c(Town *o) {
    Thing *list[24];
    s32 n    = 0;
    s32 flag = 0;
    s32 now  = data_0213e2f4->now;
    Node *node;

    for (node = func_020455a4(&data_027e0014[data_027e0000]); node != 0; node = node->next) {
        Thing *t = node->thing;
        if (t->kind == 2) {
            u16 id = t->id;
            if (id < 0x18) {
                list[n++] = t;
                if (id == 5 && func_02073344(data_0213e2f4->phase) != 0) {
                    flag = 1;
                }
            }
        }
    }
    for (s32 i = 0; i < n; i++) {
        Thing *t = list[i];
        if (t->id == 5 && func_02073344(data_0213e2f4->phase) != 0) {
            continue;
        }
        Ent *e = &data_0213e2f4->town.ents[t->id];
        if (e->flags & 1) {
            continue;
        }
        if (now < e->time) {
            continue;
        }
        if (e->state != 3 && e->state != 5 && e->state != 10) {
            continue;
        }
        if (flag) {
            e->SetMood(5, 1);
            e->time = now + 0x3c;
        } else {
            for (s32 j = 0; j < n; j++) {
                if (j != i) {
                    u8 mood = o->ents[list[j]->id].mood;
                    if (mood == 5 || (mood == 2 && !e->LikesPlayer())) {
                        mood = 0;
                    }
                    if (e->mood != mood) {
                        if (func_01ffc22c(list[(u32) i]->pos - list[j]->pos) < Fx32(0x10000)) {
                            if (func_0204c9f8(0x1c2) == 0) {
                                e->SetMood(mood, 1);
                                e->time = now + 0x3c;
                            }
                        }
                    }
                }
            }
        }
    }
}
}
