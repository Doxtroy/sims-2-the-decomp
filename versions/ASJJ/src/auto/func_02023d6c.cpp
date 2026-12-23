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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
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
        return Vec3(x.v - b.x.v, (y - b.y).v, (z - b.z).v);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xa - 8];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[3];
    u8 queue[4];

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

/* animation event: built by func_0201d10c */
struct AnimEvt {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x20 - 0x14];
    Ent *target;
    u8 pad24[0x2c - 0x24];
    Fx32 speed;
    u16 anim;
    u8 pad32[0x3c - 0x32];
};

/* attach event: built by func_0202add0 */
struct AttachEvt {
    u8 pad0[0x10];
    Ent *target;
    Vec3 ofs;
    Fx32 f20;
};

/* built by func_02019674 */
struct LinkEvt {
    u8 pad0[0x10];
    Ent *target;
    u8 f14;
};

/* built by func_0201cc1c */
struct HoldEvt {
    u8 pad0[0x10];
    Ent *target;
    s32 f14;
    u8 f18;
};

/* walk event: built by func_0201a48c */
struct WalkEvt {
    u8 pad0[0x10];
    Vec3 pos;
    Fx32 f1c;
    Fx32 f20;
    u8 pad24[2];
    u8 f26;
    u8 f27;
    u16 anim;
    u8 f2a;
};

struct Game {
    u8 pad0[0xf8];
    Ent *active;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x48 - 8];
    s16 delay;
};

extern "C" {
extern Game *data_0213e0a8;
s32 func_01ffaf60(void *, s32, s32);
s32 func_01ffaf28(void *, s32, s32);
void func_01ffac40(void *, Act *);
void *func_0201d10c(AnimEvt *);
void *func_0202add0(AttachEvt *);
void *func_02019674(LinkEvt *);
void *func_0201cc1c(HoldEvt *);
void *func_0201a48c(WalkEvt *);
void func_02018ac4(void *);
s32 func_0202201c(Act *, s32);
void func_020117e8(Ent *, s32, void *, Act *);
void func_020117d8(Ent *, s32, void *, Act *);
Ent *func_020468a0(s32, s32, s32);
Ent *func_02014c28(Ent *, s32);
void func_02011080(Ent *, Ent *, s32);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

extern "C" void func_02023d6c(Act *o) {
    if (!func_01ffaf60(data_0213e0a8->active->queue, 7, 0) && !func_01ffaf60(data_0213e0a8->active->queue, 0x32, 0)) {
        return;
    }
    if (func_01ffaf28(data_0213e0a8->active->queue, 8, 0)) {
        return;
    }
    if (o->delay != 0) {
        return;
    }
    func_01ffac40(o->ent->queue, o);
    o->delay = 0x96;

    AnimEvt anim;
    func_0201d10c(&anim);
    anim.anim = 0xb9;
    anim.f10  = func_0202201c(o, 4);
    func_020117e8(o->ent, 3, &anim, o);

    Ent *a = func_020468a0(0x214, 0, 4);
    if (a != 0) {
        a = func_02014c28(a, 0x125);
    }
    AttachEvt att;
    func_0202add0(&att);
    att.f20    = Fx32(0x4000);
    att.ofs    = Vec3(0, 0x8000, 0);
    att.target = data_0213e0a8->active;
    func_020117d8(a, 0x45, &att, 0);
    a->flags &= ~1;

    Ent *b = func_020468a0(0x214, 0, 4);
    if (b != 0) {
        b = func_02014c28(b, 0x124);
    }
    Move(b, o->ent->GetPos());
    b->flags &= ~4;
    b->flags &= ~0x20000;

    LinkEvt link;
    func_02019674(&link);
    func_020117d8(b, 0x1e, &link, 0);
    link.target = a;
    func_020117e8(b, 0x1e, &link, 0);
    anim.anim   = 0xc0;
    anim.f10    = 0x117;
    anim.target = a;
    func_020117e8(b, 3, &anim, 0);

    HoldEvt hold;
    func_0201cc1c(&hold);
    hold.target = a;
    hold.f14    = 1;
    hold.f18    = 1;
    func_020117e8(b, 0x36, &hold, 0);
    hold.target = b;
    hold.f18    = 0;
    func_020117e8(b, 0x36, &hold, 0);

    WalkEvt walk;
    func_0201a48c(&walk);
    walk.f20  = Fx32(0x1000);
    walk.f1c  = Fx32(0x2000);
    walk.f27  = 0;
    walk.pos  = data_0213e0a8->active->GetPos() - Vec3(0, 0x3000, 0);
    walk.anim = 0xba;
    func_020117e8(b, 6, &walk, 0);

    func_02011080(o->ent, data_0213e0a8->active, 0);
    func_02011080(data_0213e0a8->active, o->ent, 0);

    Fx32 d(-0xf000);
    if (o->ent->id == 0x28) {
        d = Fx32(-0x2d000);
    }
    anim.target = data_0213e0a8->active;
    anim.anim   = 0x13;
    anim.f10    = -1;
    anim.speed  = d / Fx32(0x28000);
    func_020117e8(data_0213e0a8->active, 3, &anim, 0);
    func_020117e8(data_0213e0a8->active, 3, &anim, 0);
    func_020117e8(data_0213e0a8->active, 3, &anim, 0);
    func_020117e8(data_0213e0a8->active, 3, &anim, 0);
    func_02018ac4(&walk);
    func_02018ac4(&hold);
    func_02018ac4(&link);
    func_02018ac4(&att);
    func_02018ac4(&anim);
}
