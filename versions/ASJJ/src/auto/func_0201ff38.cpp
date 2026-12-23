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
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        Copy(b);
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Queue {
    u8 pad0[8];
    s32 count;
    s32 pos;
    void Clear() {
        count = 0;
        pos   = 0;
    }
};

enum ActorId {
    ACTOR_ID_0   = 0,
    ACTOR_ID_END = 0x14b
};

enum Place {
    PLACE_0  = 0,
    PLACE_1E = 0x1e
};

struct Actor {
    void *vt;
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[3];
    u8 fe0[0x128 - 0xe0];
    u8 f128[8];
    Queue *queue;
    Actor *partner;
    u8 pad138[0x214 - 0x138];
    u8 f214[4];
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    ActorId GetId() const {
        return (ActorId) id;
    }
};

static inline void Move(Actor *a, const Vec3 &p) {
    a->SetPos(p);
}

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x34 - 8];
    u8 f34;
    u8 pad35[3];
    s32 f38;
    s32 f3c;
    u8 pad40[4];
    Actor *target;
    Actor *f48;
    s16 id;
};

enum Career {
    CAREER_0   = 0,
    CAREER_MAX = 0x7fffffff
};

struct Sim {
    s32 f0;
    s32 f4;
    s32 goal;
    s32 fc;
    s32 state;
    u8 pad14[6];
    u8 job;
    u8 pad1b[0x2c - 0x1b];
    Career GetJob() const {
        return (Career) job;
    }
};

struct Info {
    s32 id;
    s32 type;
    s8 kind;
};

struct Party {
    u8 pad[4];
};

struct Homes {
    u8 owner[0x2a];
    u8 Get(Place i) const {
        const u8 *p = owner;
        p += i;
        return *p;
    }
};

struct Game {
    u32 flags;
    u8 pad4[0x21e4 - 4];
    Sim sims[13];
    u8 pad2418[0x2444 - 0x2420];
    Actor *f243c;
    u8 pad2440[0x2fac - 0x2448];
    u8 f2fa4[0x4200 - 0x2fac];
    u8 party[0x44a4 - 0x4200];
    Homes homes;
    Sim *GetSim(ActorId i) {
        Sim *p = sims;
        p += i;
        return p;
    }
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
    Actor *player;
    Place GetPlace() const {
        return (Place) level;
    }
};

struct Spot {
    Vec3 pos;
    u8 padc[0x19 - 0xc];
    u8 dir;
};

struct Msg03 {
    u8 base[0x10];
    s32 sound;
    u8 pad14[0x30 - 0x14];
    u16 kind;
    u8 pad32[0xa];
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 time;
    u8 pad1e[0x30 - 0x1e];
    u16 f30;
    u16 f32;
    u8 pad34[0x40 - 0x34];
    s32 sound;
    u8 pad44[4];
};

struct Msg0a {
    u8 base[0x28];
};

struct Msg10 {
    u8 base[0x10];
    u8 pad10[0x28 - 0x10];
    Actor *target;
    u8 pad2c[4];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[0xc];
};

struct Msg21 {
    u8 base[0x10];
    Actor *who;
    u16 kind;
    u8 pad16[2];
    Actor *arg;
};

struct Flag302 {
    u8 flags;
    u8 pad[0x302 - 1];
};

extern "C" {
extern World *data_0213e0a8;
extern Game *data_0213df5c;
extern Sys *data_02139a84;
extern u32 data_0211d27c[];
extern u32 data_0211d2dc[];
extern Info data_0211d33c[];
extern Flag302 data_0213e538[];

s32 func_01ffaf28(void *, s32, s32);
void func_01ffac40(void *, Obj *);
Fx32 func_01ffc22c(const Vec3 &);
s32 func_020730a4(void *);
s32 func_020646f8(Game *, s32);
void func_02067a18(Mode *, Actor *);
void func_0208b244(Queue *);
void func_020269fc(Msg08 *);
void func_02019ccc(Msg10 *);
void func_0201b020(Msg0a *);
void func_0201d10c(Msg03 *);
void func_02027708(Msg21 *);
void func_0201c9f0(Msg1b *);
void func_02018ac4(void *);
void func_020117e8(Actor *, s32, void *, Obj *);
void func_020117d8(Actor *, s32, void *, Obj *);
s32 func_0208265c(Sim *, s32);
Actor *func_02086d00(World *, Actor *, s32, s32, Fx32, s32, s32);
s32 func_02081e40(Sim *, s32, s32);
s32 func_0204cbc0(s32, s32);
s32 func_0209b190(World *, s32);
Spot *func_0209b1f0(World *, s32, u8);
void func_0209afa0(Spot *, Vec3 *);
s32 func_0207354c(void *, s32);
s32 func_0207f914(Sim *, s32);
void func_02018af0(void *, s32, Vec3 *, s32);
s32 func_0204c934(s32);
void func_02011080(Actor *, Actor *, s32);
s32 func_020828f4(void *, s32, s32, s32);
s32 func_02082d58(void *, s32);
void func_020884f0(void *, Actor *, s32, u16, s32);
Actor *func_02086fc4(World *, Actor *, s32, s32);
Actor *func_02087150(World *, s32, s32);
s32 func_0200aac4(Actor *, s32);
void func_02011090(Actor *, s32, s32, s32, s32);
}

static inline bool IsAway(Obj *o) {
    u32 v = data_0213df5c->homes.Get(data_0213e0a8->GetPlace());
    return v < 0x2a && v != data_0211d27c[o->owner->id];
}

static inline s32 GetMode() {
    Mode *m = data_02139a84->mode;
    return m ? m->state : 0x32;
}

static inline bool IsUnlocked(s32 i) {
    return data_0213e538[i].flags & 1;
}

static inline bool IsFree(u32 id) {
    bool ok = true;
    if (id >= 0x11 && id <= 0x16) {
        if (!IsUnlocked(id - 0x11)) {
            ok = false;
        }
    }
    return ok;
}

static inline bool HasInfo(s32 id) {
    bool found = false;
    for (u16 i = 0; data_0211d33c[i].id != 0x14b; i++) {
        if (id == data_0211d33c[i].id) {
            found = true;
            break;
        }
    }
    return found;
}

extern "C" void func_0201ff38(Obj *o) {
    if (func_01ffaf28(o->owner->fe0, 0x18, 0)) {
        return;
    }
    if (o->f38 > 0 && o->f34 == 0) {
        o->f38--;
    }
    if (o->id == 0x69) {
        u32 v = data_0213df5c->homes.Get(data_0213e0a8->GetPlace());
        if (v < 0x2a && v != data_0211d27c[o->owner->id]) {
            o->id = -1;
        }
    }
    if (func_020730a4(data_0213df5c->party) == 0 && func_020646f8(data_0213df5c, 0x26) != 0) {
        Actor *t = data_0213df5c->f243c;
        if (t != 0) {
            o->owner->queue->Clear();
            Mode *m = data_02139a84->mode;
            if ((m ? m->state : 0x32) == 0xc) {
                func_02067a18(m, o->owner);
            }
            Msg08 m8;
            func_020269fc(&m8);
            m8.f30  = 0x54;
            m8.time = 0;
            func_020117e8(o->owner, 8, &m8, o);
            Msg10 m10;
            func_02019ccc(&m10);
            m10.target = t;
            func_020117e8(o->owner, 0x10, &m10, o);
            func_02018ac4(&m10);
            func_02018ac4(&m8);
            return;
        }
    }
    if (o->target != 0) {
        if (o->owner->partner != 0) {
            o->owner->queue->Clear();
            func_0208b244(o->owner->queue);
            Mode *m = data_02139a84->mode;
            if ((m ? m->state : 0x32) == 0xc) {
                func_02067a18(m, o->owner);
            }
            if (o->owner->partner == o->target) {
                o->target->partner = 0;
            }
            o->owner->partner = 0;
        }
        o->target = 0;
    }
    if (!func_01ffaf28(o->owner->fe0, 10, 0)) {
        Msg0a m;
        func_0201b020(&m);
        func_020117d8(o->owner, 10, &m, o);
        func_02018ac4(&m);
    }
    if (data_0213df5c->flags & 0x20) {
        if (func_01ffc22c(data_0213e0a8->player->GetPos() - o->owner->GetPos()) < Fx32(0x64000)) {
            Msg03 m3;
            func_0201d10c(&m3);
            m3.kind = 0x14;
            func_020117e8(o->owner, 3, &m3, o);
            m3.kind = 0x13;
            func_020117e8(o->owner, 3, &m3, o);
            m3.kind  = 0x12;
            m3.sound = func_0208265c(&data_0213df5c->sims[o->owner->id], 8);
            func_020117e8(o->owner, 3, &m3, o);
            func_02018ac4(&m3);
            return;
        }
    }
    if (func_02086d00(data_0213e0a8, o->owner, 2, 0x37, Fx32(0x384000), -1, 1) != 0 &&
        func_02081e40(data_0213df5c->sims, 0x863, -1) != 0) {
        Msg03 m3;
        func_0201d10c(&m3);
        m3.kind = 0x14;
        func_020117e8(o->owner, 3, &m3, o);
        m3.kind = 0x13;
        func_020117e8(o->owner, 3, &m3, o);
        m3.kind  = 0x12;
        m3.sound = func_0208265c(&data_0213df5c->sims[o->owner->id], 8);
        func_020117e8(o->owner, 3, &m3, o);
        func_02018ac4(&m3);
        return;
    }
    if ((u16) func_0204cbc0(0, 1000) <= 5) {
        s32 st = data_0213df5c->GetSim(o->owner->GetId())->state;
        if (st == 3 || st == 5 || st == 10) {
            s32 n = func_0209b190(data_0213e0a8, 0);
            Vec3 v(0, 0, 0);
            if (n > 0) {
                func_0209afa0(func_0209b1f0(data_0213e0a8, 0, func_0204cbc0(0, (u8) (n - 1))), &v);
                if (data_0213e0a8->level != 0x14 && data_0213e0a8->level != 0x13) {
                    s32 cnt    = func_0209b190(data_0213e0a8, 0x12);
                    Spot *best = 0;
                    for (s32 i = 0; i < cnt; i++) {
                        Spot *s = func_0209b1f0(data_0213e0a8, 0x12, i);
                        if (best == 0 || func_01ffc22c(s->pos - v) < func_01ffc22c(best->pos - v)) {
                            best = s;
                        }
                    }
                    if (func_0207354c(data_0213df5c->party, best->dir) != 0 &&
                        func_0207f914(data_0213df5c->sims, best->dir) != 0) {
                        Vec3 saved = o->owner->GetPos();
                        Move(o->owner, best->pos);
                        Actor *t = func_02086d00(data_0213e0a8, o->owner, 0xf, -1, Fx32(0x64000), -1, 0);
                        Move(o->owner, saved);
                        if (t != 0) {
                            o->f48 = t;
                        }
                        data_0213df5c->sims[o->owner->id].goal = best->dir;
                        func_02018af0(o->owner->f128, 0x1f, &v, 2);
                    }
                } else {
                    if (data_0213e0a8->level == 0x14) {
                        v                                      = Vec3(-0x1000, 0, 0x5d000);
                        data_0213df5c->sims[o->owner->id].goal = 0xd;
                        if (func_0204c934(0x42) != 0) {
                            if (func_0204c934(0x32) != 0) {
                                data_0213df5c->sims[o->owner->id].goal = 0x13;
                            } else {
                                data_0213df5c->sims[o->owner->id].goal = 0x1b;
                            }
                        }
                    } else {
                        v = Vec3(0x1000, 0x5000, -0x76000);
                        if (func_0204c934(0x32) != 0) {
                            data_0213df5c->sims[o->owner->id].goal = 0xd;
                        } else {
                            data_0213df5c->sims[o->owner->id].goal = 0x1b;
                        }
                    }
                    func_02018af0(o->owner->f128, 0x1f, &v, 2);
                }
            }
        }
    }
    if ((u16) func_0204cbc0(0, 1000) <= 500 && o->f3c == 0 && !(data_0213df5c->flags & 0x20)) {
        Vec3 d = data_0213e0a8->player->GetPos() - o->owner->GetPos();
        if (func_01ffc22c(d) <= Fx32(0x9c4000)) {
            o->f3c = 500;
            Msg03 m3;
            func_0201d10c(&m3);
            Sim *s   = data_0213df5c->GetSim(o->owner->GetId());
            m3.sound = func_0208265c(s, s->job + 4);
            m3.kind  = 0x4d;
            switch (data_0213df5c->sims[o->owner->id].job) {
                case 0:
                    break;
                case 1:
                    m3.kind = 0x10c;
                    break;
                case 2:
                    m3.kind = 0xe8;
                    break;
                case 3:
                    m3.kind = 0x120;
                    break;
                case 4:
                    m3.kind = 0x12c;
                    break;
            }
            func_02011080(o->owner, data_0213e0a8->player, 0);
            func_020117e8(o->owner, 3, &m3, o);
            if (func_020828f4(data_0213df5c->f2fa4, o->owner->id, 0, 0) == 1 ||
                func_02082d58(data_0213df5c->f2fa4, o->owner->id) != 0xd8) {
                o->f3c = 100;
                func_020884f0(o->owner->f214, o->owner, 4, 0, 0x3c);
            } else {
                func_020884f0(o->owner->f214, o->owner, 0, data_0213df5c->sims[o->owner->id].GetJob(), 0x3c);
            }
            func_02018ac4(&m3);
            return;
        }
    }
    if (o->f3c > 0) {
        o->f3c--;
    }
    if (func_0204c934(0x5a) != 0) {
        u16 i;
        Actor *t = data_0213e0a8->player->partner;
        if (t != 0) {
            const u32 *ids = data_0211d2dc;
            for (i = 0; ids[i] != 0x14b; i++) {
                if (ids[i] == t->GetId()) {
                    o->target = t;
                    func_01ffac40(o->owner->fe0, o);
                    Msg21 m21;
                    func_02027708(&m21);
                    m21.arg  = o->target;
                    m21.kind = 0x58;
                    m21.who  = o->owner;
                    func_020117e8(o->owner, 0x21, &m21, o);
                    Msg1b m1b;
                    func_0201c9f0(&m1b);
                    m1b.pos   = o->target->GetPos();
                    m1b.speed = Fx32(0xc000);
                    func_020117e8(o->owner, 0x1b, &m1b, o);
                    func_02018ac4(&m1b);
                    func_02018ac4(&m21);
                    return;
                }
            }
        }
    }
    s32 done = 0;
    u16 r    = func_0204cbc0(0, 1000);
    if ((r <= 100 || IsAway(o)) && data_0213e0a8->level != 0x1e) {
        if (r <= 100) {
            o->target = func_02086fc4(data_0213e0a8, o->owner, 0xb, -1);
        } else {
            o->target = func_02087150(data_0213e0a8, 0xb, 0x69);
        }
        if (o->target != 0 && o->target->partner == 0) {
            u32 id = o->target->id;
            if (o->id != (s32) id && IsFree(id) && HasInfo(id)) {
                func_01ffac40(o->owner->fe0, o);
                Msg21 m21;
                func_02027708(&m21);
                m21.arg  = o->target;
                m21.kind = 0x57;
                m21.who  = o->owner;
                func_020117e8(o->owner, 0x21, &m21, o);
                Msg1b m1b;
                func_0201c9f0(&m1b);
                m1b.pos   = o->target->GetPos();
                m1b.speed = Fx32(0xc000);
                func_020117e8(o->owner, 0x1b, &m1b, o);
                done = 1;
                func_02018ac4(&m1b);
                func_02018ac4(&m21);
            }
        }
    }
    if (func_0204c934(0x46) != 0) {
        s32 n     = func_0209b190(data_0213e0a8, 0xd);
        s32 level = data_0213e0a8->level;
        if (((level == 0x1a || level == 0x10) && GetMode() == 0x12) || (level != 0x1a && level != 0x10)) {
            Vec3 v(0, 0, 0);
            if (n > 0) {
                o->id = -1;
                func_0209afa0(func_0209b1f0(data_0213e0a8, 0xd, func_0204cbc0(0, (u8) (n - 1))), &v);
                Msg1b m1b;
                func_0201c9f0(&m1b);
                m1b.pos   = v;
                m1b.speed = Fx32(0x5000);
                Msg03 m3;
                func_0201d10c(&m3);
                Msg08 m8;
                func_020269fc(&m8);
                m8.time  = func_0204cbc0(0x96, 0x12c);
                m8.f30   = 0xac;
                m8.f32   = 0xad;
                m8.sound = func_0208265c(&data_0213df5c->sims[o->owner->id], 3);
                func_020117e8(o->owner, 8, &m8, o);
                func_020117e8(o->owner, 0x1b, &m1b, o);
                func_02011090(o->owner, func_0200aac4(o->owner, 0), 0, 1, 0);
                func_02018ac4(&m8);
                func_02018ac4(&m3);
                func_02018ac4(&m1b);
                return;
            }
        }
    }
    if (done == 0) {
        o->target = 0;
    }
}
