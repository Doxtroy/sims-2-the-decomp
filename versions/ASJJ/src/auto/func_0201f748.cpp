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
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Queue {
    u8 pad0[8];
    s32 count;
    s32 pos;
    u8 items[8];
    u8 pad18[0x14];
    s32 f2c;
    s32 f30;
    u8 &At(u32 i) {
        return items[i];
    }
    void Insert(u8 v) {
        s32 i;
        for (i = count; i > pos; i--) {
            At(i) = At(i - 1);
        }
        items[pos] = v;
        pos++;
        count++;
    }
    void Clear() {
        count = 0;
        pos   = 0;
    }
};

struct Actor {
    void *vt;
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x6c];
    Vec3 pos;
    u8 pad84[0x5c];
    u8 fe0[0x48];
    u8 f128[8];
    Queue *queue;
    Actor *partner;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Ent {
    u8 pad0[4];
    Vec3 pos;
};

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x3c];
    Actor *target;
    u8 pad48[4];
    u16 id;
};

struct Info {
    s32 id;
    s32 type;
    s8 kind;
};

struct Slot {
    u8 type, a, b, c;
};

struct Group {
    Slot slots[14];
    s32 counts[7];
    s32 n;
};

extern "C" {
extern u16 data_0211d270[];
void *func_020468a0(s32, s32, s32);
Actor *func_02014c28(void *, s32);
u16 func_020c3ab0(s32);
s32 func_020445ec(s32);
void func_020c19b8(Actor *, s32, s32, s32, s32);
}

struct Party {
    Group groups[8];
    u8 pad2c0[0x20];
    s32 cur;
    Actor *actors[14];
    Group &Cur() {
        return groups[cur];
    }
    void Find(s32 &i, Actor *a) {
        for (i = 0; i < Cur().n; i++) {
            if (actors[i] == a) {
                return;
            }
        }
        i = -1;
    }
    void Replace(s32 idx, Actor *old, s32 kind) {
        Slot *s  = &groups[*(volatile s32 *) &cur].slots[idx];
        Queue *q = old->queue;
        s->type  = data_0211d270[q->f30 * 3 + kind];
        Cur().counts[q->f2c]--;
        Cur().counts[0]++;
        actors[idx] = 0;
        void *mem   = func_020468a0(0x214, 0, 4);
        Actor *n    = (Actor *) mem;
        if (mem) {
            n = func_02014c28(mem, s->type);
        }
        actors[idx] = n;
        actors[idx]->flags &= ~1;
        func_020c19b8(actors[idx], s->a, s->b, s->c, func_020445ec(func_020c3ab0(cur)));
    }
};

struct Sim {
    u8 pad0[0x1a];
    u8 state;
    u8 pad1b[0x11];
};

struct Game {
    u8 pad0[0x21e4];
    Sim sims[4];
    u8 pad228c[0x41f8 - 0x228c];
    Party party;
};

struct Mode {
    u8 pad0[4];
    s32 state;
};

struct Sys {
    u8 pad0[0xdac];
    Mode *mode;
};

struct World {
    u8 pad0[0xf4];
    s32 level;
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x20];
    u16 kind;
    u8 pad32[0xa];
};

struct Msg21 {
    u8 base[0x10];
    Actor *who;
    u16 kind;
    u8 pad16[2];
    s32 arg;
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[0x14];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[0xc];
};

struct Msg4a {
    u8 base[0x10];
    s32 f10;
    u8 pad14[4];
};

extern "C" {
void func_01ffac40(void *, Obj *);
void func_0208b280(Queue *);
void func_02067a18(Mode *, Actor *);
s32 func_0204cbc0(s32, s32);
s32 func_020735bc(Party *);
void *func_020468a0(s32, s32, s32);
Actor *func_02014c28(void *, s32);
u16 func_020c3ab0(s32);
s32 func_020445ec(s32);
void func_020c19b8(Actor *, s32, s32, s32, s32);
void func_0201ea74(Obj *, Actor *, Actor *, s32);
void func_0201c9f0(void *);
void func_0201d10c(void *);
void func_02019ccc(void *);
void func_02027708(void *);
void func_02027914(void *);
void func_020117e8(Actor *, s32, void *, void *);
s32 func_0200aac4(Actor *, s32);
void func_02011090(Actor *, s32, s32, s32, s32);
void func_02018ac4(void *);
void func_0208ed24(Queue *, s32);
Ent *func_02014ea4(Actor *, const Vec3 *);
void func_0201e800(Obj *);
void func_0201e95c(Obj *);
void func_02018af0(void *, s32, Actor *, s32);
extern Info data_0211d33c[];
extern Sys *data_02139a84;
extern Game *data_0213df5c;
extern World *data_0213e0a8;

s32 func_0201f748(Obj *o, Actor *a) {
    s32 t;
    u16 i;

    o->target = a;
    if (o->target->partner == 0) {
        o->id              = o->target->id;
        o->target->partner = o->owner;
        o->owner->partner  = o->target;
        func_01ffac40(o->owner->fe0, o);
        t = o->target->id;
        for (i = 0; data_0211d33c[i].id != 0x14b; i++) {
            if (t == data_0211d33c[i].id) {
                t = i;
                break;
            }
        }
        func_0208b280(o->owner->queue);
        o->owner->queue->Insert(0x5c);
        Mode *m = data_02139a84->mode;
        if ((m ? m->state : 0x32) == 0xc) {
            func_02067a18(m, o->owner);
        }
        if (data_0213df5c->sims[o->owner->id].state == 1) {
            t = data_0211d33c[t].kind;
            if (t != -1 && data_0213df5c->party.cur != -1 && func_0204cbc0(0, 1000) < 0x32 &&
                (data_0213e0a8->level != 0x14 || func_020735bc(&data_0213df5c->party) == 0)) {
                Slot *s;
                Actor *old;
                s32 idx;
                Party *p;
                Queue *q;
                void *mem;
                Actor *n;
                p = &data_0213df5c->party;
                p->Find(idx, o->target);
                old     = (*(Game *volatile *) &data_0213df5c)->party.actors[idx];
                s       = &p->groups[*(volatile s32 *) &p->cur].slots[idx];
                q       = old->queue;
                s->type = data_0211d270[q->f30 * 3 + t];
                p->Cur().counts[q->f2c]--;
                p->Cur().counts[0]++;
                p->actors[idx] = 0;
                mem            = func_020468a0(0x214, 0, 4);
                n              = (Actor *) mem;
                if (mem) {
                    n = func_02014c28(mem, s->type);
                }
                p->actors[idx] = n;
                p->actors[idx]->flags &= ~1;
                func_020c19b8(p->actors[idx], s->a, s->b, s->c, func_020445ec(func_020c3ab0(p->cur)));
                func_0201ea74(o, old, p->actors[idx], t);
            }
        } else {
            s32 n = t;
            t     = data_0211d33c[n].type;
            if (t == 3) {
                if (data_0211d33c[n].id == 0x2a) {
                    Msg1b m1b;
                    Msg03 m3;
                    Msg10 m10;
                    func_0201c9f0(&m1b);
                    m1b.pos   = o->target->GetPos();
                    m1b.speed = Fx32(0xa000);
                    func_0201d10c(&m3);
                    func_02019ccc(&m10);
                    m10.pos = o->target->GetPos();
                    m3.kind = 0x54;
                    func_020117e8(o->owner, 3, &m3, o);
                    func_020117e8(o->owner, 0x10, &m10, o);
                    func_020117e8(o->owner, 0x1b, &m1b, o);
                    func_02011090(o->owner, func_0200aac4(o->owner, 0), 0, 1, 0);
                    func_02018ac4(&m10);
                    func_02018ac4(&m3);
                    func_02018ac4(&m1b);
                } else if (data_0211d33c[n].id == 0x69) {
                    Msg21 m21;
                    Msg1b m1b;
                    Msg03 m3;
                    Msg10 m10;
                    func_02027708(&m21);
                    m21.who  = o->owner;
                    m21.kind = 0x5e;
                    func_0201c9f0(&m1b);
                    m1b.pos   = o->target->GetPos();
                    m1b.speed = Fx32(0x8000);
                    func_0201d10c(&m3);
                    func_02019ccc(&m10);
                    m10.pos = o->target->GetPos();
                    m3.kind = 0x52;
                    func_020117e8(o->owner, 0x21, &m21, o);
                    func_020117e8(o->owner, 3, &m3, o);
                    func_020117e8(o->owner, 0x10, &m10, o);
                    func_020117e8(o->owner, 0x1b, &m1b, o);
                    func_02011090(o->owner, func_0200aac4(o->owner, 0), 0, 1, 0);
                    func_02018ac4(&m10);
                    func_02018ac4(&m3);
                    func_02018ac4(&m1b);
                    func_02018ac4(&m21);
                } else if (data_0211d33c[n].id == 0x37) {
                    if (data_0213df5c->party.pad2c0[5] != 0) {
                        Queue *q = o->target->queue;
                        data_0213df5c->party.pad2c0[5]--;
                        func_0208ed24(q, data_0213df5c->party.pad2c0[5]);
                        q->Clear();
                        q->Insert(0x3d);
                        Msg1b m1b;
                        Msg03 m3;
                        Msg10 m10;
                        Msg4a m4a;
                        func_0201c9f0(&m1b);
                        m1b.pos   = func_02014ea4(o->target, &o->owner->pos)->pos;
                        m1b.speed = Fx32(0x2000);
                        func_0201d10c(&m3);
                        func_02019ccc(&m10);
                        m10.pos = o->target->GetPos();
                        m3.kind = 0x52;
                        func_02027914(&m4a);
                        m4a.f10 = 0xf;
                        func_020117e8(o->owner, 0x4a, &m4a, o);
                        func_020117e8(o->owner, 3, &m3, o);
                        func_020117e8(o->owner, 0x10, &m10, o);
                        func_020117e8(o->owner, 0x1b, &m1b, o);
                        func_02011090(o->owner, func_0200aac4(o->owner, 0), 0, 1, 0);
                        func_02018ac4(&m4a);
                        func_02018ac4(&m10);
                        func_02018ac4(&m3);
                        func_02018ac4(&m1b);
                    } else {
                        func_0201e800(o);
                    }
                }
            }
            if (t == 1) {
                func_0201e95c(o);
            } else if (t == 2) {
                func_0201e800(o);
            } else if (t == 0) {
                func_02018af0(o->target->f128, 0xa, o->owner, 2);
            }
        }
    }
    return 0;
}
}
