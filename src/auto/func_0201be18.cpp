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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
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
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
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

struct Link {
    virtual ~Link();
};

struct Ent {
    u8 pad0[0xc];
    u16 kind;
    u8 pade[2];
    Vec3 vel;
    u8 pad1c[8];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[3];
    u8 queue[0x130 - 0xe0];
    Link *f130;
    Ent *f134;
    u8 pad138[0x1f8 - 0x138];
    u16 f1f8 : 1;
    u8 pad1fa[4];
    u16 anim;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

struct Spot {
    s32 f0;
    Vec3 pos;
};

struct Graph {
    void *n[32];
    u8 count;
};

struct World {
    u8 pad0[0x6c];
    Graph graph;
    u8 padf0[0xfc - 0x6c - 0x84];
    void *room;
};

/* built by func_0201dcf0 */
struct Msg46 {
    u8 base[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
};

/* built by func_0201a49c */
struct WalkEvt {
    u8 base[0x10];
    Vec3 pos;
    Fx32 f1c;
    Fx32 f20;
    u8 pad24[2];
    u8 f26;
    u8 f27;
    u16 anim;
    u8 f2a;
};

/* built by func_02028a90 */
struct Msg30 {
    u8 base[0x10];
    u8 f10;
    u8 f11;
    u8 pad12[2];
};

/* built by func_02026344 */
struct Msg49 {
    u8 base[0x10];
};

/* built by func_0201d124 */
struct AnimEvt {
    u8 base[0x10];
    u8 pad10[0x20];
    u16 anim;
    u8 pad32[0xa];
};

struct Act {
    void *vt;
    u8 pad4[0x13 - 4];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Vec3 target;
    Ent *goal;
    Ent *ent;
    Fx32 radius;
    s32 f40;
    u16 anim;
    u8 f46;
    u8 f47;
    u8 f48;
    u8 f49;
    u8 f4a;
    u8 f4b;
    Vec3 next;
    Fx32 speed;
    s8 f5c;
    u8 pad5d[3];
    s8 *path;
    u8 idx;
    u8 f65;
    u8 pad66[2];
    s32 f68;
    Vec3 last;
    Vec3 far;
    s32 timer;
};

extern "C" {
extern World *data_0213e580;
Spot *func_0200b828(void *, s32, s32);
Fx32 func_01ffc22c(const Vec3 &);
void func_02011090(Ent *, s32, s32, s32, s32);
s8 *func_020536e4(Graph *, const Vec3 *, const Vec3 *);
void func_02053cac(Graph *, u8, Vec3 *);
Fx32 func_02053cf0(Graph *, u8);
void func_020873e4(World *, Ent *);
void func_02084874(void *, u8);
void func_0201b0dc(Act *);
s32 func_01ffaf28(void *, s32, s32);
void func_01ffabc8(void *, s32, s32);
void func_0201dcf0(Msg46 *);
void func_0201a49c(WalkEvt *);
void func_02028a90(Msg30 *);
void func_02026344(Msg49 *);
void func_0201d124(AnimEvt *);
void func_020117e8(Ent *, s32, void *, void *);
void func_020117d8(Ent *, s32, void *, void *);
void func_0201c6cc(Msg30 *);
void func_020190b0(WalkEvt *);
void func_0201c6b4(Msg46 *);
void func_020193c4(AnimEvt *);
void func_0201c69c(Msg49 *);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

static inline void Destroy(Link *p) {
    delete p;
}

/* stuck: puts the actor on the target through the event queue */
static inline void Warp(Act *o) {
    Msg46 hide;
    func_0201dcf0(&hide);
    WalkEvt walk;
    func_0201a49c(&walk);
    if (o->f48 != 0) {
        Msg30 m;
        func_02028a90(&m);
        m.f11 = o->f48;
        func_020117e8(o->ent, 0x30, &m, 0);
        func_0201c6cc(&m);
    }
    hide.f20 = 1;
    hide.f1c = 0x18;
    func_020117e8(o->ent, 0x46, &hide, 0);
    walk.f2a = 1;
    walk.pos.Copy(o->target);
    func_020117e8(o->ent, 6, &walk, 0);
    hide.f20 = 0;
    func_020117e8(o->ent, 0x46, &hide, 0);
    func_02011090(o->ent, 0, 1, 1, 0);
    o->done = 1;
    func_020190b0(&walk);
    func_0201c6b4(&hide);
}

/* stuck, for an actor of kind 2 without action 0x18 queued: drops action 5 and what the actor holds */
static inline void Drop(Act *o) {
    func_01ffabc8(o->ent->queue, 5, 1);
    if (o->ent->f130 != 0) {
        Destroy(o->ent->f130);
        o->ent->f130 = 0;
    }
    if (o->ent->f134 != 0) {
        o->ent->f134->f134 = 0;
        o->ent->f134       = 0;
    }
    Msg49 m;
    func_02026344(&m);
    AnimEvt anim;
    func_0201d124(&anim);
    func_020117d8(o->ent, 0x49, &m, 0);
    anim.anim = 0x128;
    func_020117e8(o->ent, 3, &anim, 0);
    func_020193c4(&anim);
    func_0201c69c(&m);
}

/* Update of the walk-to action: follows the goal along the path, ends when it is in range, and every 64 / 384 frames
   checks whether the actor is stuck. */
extern "C" void func_0201be18(Act *o) {
    if (o->goal != 0) {
        if (o->f47 == 0) {
            o->target.Copy(o->goal->GetPos());
        } else {
            Spot *s = func_0200b828(o->goal->f24, 2, 0x7fffffff);
            o->target.Copy(s->pos);
        }
    }
    Vec3 d = o->target - o->ent->GetPos();
    if (o->anim != o->ent->anim || o->ent->f1f8 == 1) {
        if (func_01ffc22c(d) > o->radius * o->radius) {
            func_02011090(o->ent, o->anim, 1, 1, 0);
        }
    }
    if (o->path == 0 && o->f65 != 0) {
        o->path = func_020536e4(&data_0213e580->graph, &o->target, &o->ent->GetPos());
        o->idx  = 0;
    }
    if (o->path != 0) {
        if (o->path[o->idx] != -1) {
            func_02053cac(&data_0213e580->graph, o->path[o->idx], &o->next);
            if (func_01ffc22c(o->ent->GetPos() - o->next) <= func_02053cf0(&data_0213e580->graph, o->path[o->idx]) *
                                                                 func_02053cf0(&data_0213e580->graph, o->path[o->idx])) {
                o->idx++;
            }
        } else {
            o->next.Copy(o->target);
        }
    } else {
        o->f65 = 0;
        o->next.Copy(o->target);
    }
    Vec3 e = o->target - o->ent->GetPos();
    if (func_01ffc22c(e) <= o->radius * o->radius) {
        o->ent->vel = Vec3(0, 0, 0);
        if (o->f46 != 0) {
            Vec3 p(o->target);
            p.y += Fx32(0x4000);
            Move(o->ent, p);
            func_020873e4(data_0213e580, o->ent);
        }
        o->done = 1;
        if (o->f48 == 0) {
            return;
        }
        func_02084874(data_0213e580->room, o->f48);
        return;
    }
    func_0201b0dc(o);
    if (o->f4a == 0) {
        return;
    }
    if ((o->timer & 0x3f) == 0) {
        o->last.Copy(o->ent->GetPos());
    }
    if (o->timer == 0) {
        o->far.Copy(o->ent->GetPos());
    }
    s32 stuck = 0;
    o->timer++;
    if (o->timer == 0x180) {
        o->timer = 0;
        if (func_01ffc22c(Vec3(o->ent->GetPos() - o->last)) <= Fx32(0x4000)) {
            stuck = 1;
        }
    }
    if ((o->timer & 0x3f) == 0) {
        if (func_01ffc22c(Vec3(o->ent->GetPos() - o->far)) <= Fx32(0x64000)) {
            stuck = 1;
        }
    }
    if (stuck == 0) {
        return;
    }
    if (o->ent->kind != 2 || func_01ffaf28(o->ent->queue, 0x18, 0) != 0) {
        Warp(o);
    } else {
        Drop(o);
    }
}
