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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

extern "C" s32 func_020f6118(s32, s32);
static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f6118(y.v, x.v));
}

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Fx32 AngY() const {
        return Atan2(x, z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u8 pad0c[0x78 - 0xc];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xe0 - 0x90];
    u8 queue[0x1fe - 0xe0];
    u16 anim;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct World {
    u8 pad0[0xf8];
    Ent *player;
};

struct Sim {
    u8 pad0[0x10];
    s32 state;
    u8 pad14[0x2c - 0x14];
};

struct Glob {
    u32 flags;
    u8 pad4[0x21dc - 4];
    Sim sims[57];
};

struct WanderEvt {
    u8 pad0[0x24];
    u8 f24;
    u8 f25;
    u8 f26;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    s8 val;
    u8 pad29[0x3d - 0x29];
    s8 timer;
    u8 pad3e[0x44 - 0x3e];
    Ent *other;
};

extern "C" {
extern World *data_0213e580;
extern Glob *data_0213e434;
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern Fx32 data_027e111c;
extern const Fx32 data_027e1130;
Ent *func_02086e18(World *, Ent *, s32, s32, Fx32, s32, s32);
s32 func_0204cbb4(s32, s32);
void func_02022d40(Act *, Ent *);
s32 func_01ffaf28(void *, s32, Act *);
void func_0201b038(WanderEvt *);
void func_020117d8(Ent *, s32, void *, Act *);
void func_02018acc(void *);
Fx32 func_01ffc22c(const Vec3 &);
void func_020230f4(Act *);
s32 func_020235a0(Act *);
void func_02023bc8(Act *);
void func_02023d24(Act *);
s32 func_02021508(Act *, s8, s32);
void func_02023620(Act *);
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < data_027e1104.v) {
        a.v += data_027e110c.v;
    }
    while (a.v > data_027e110c.v) {
        a.v -= data_027e110c.v;
    }
    return a;
}

static inline void Wander(Act *o) {
    WanderEvt evt;
    func_0201b038(&evt);
    evt.f24 = 0;
    func_020117d8(o->ent, 10, &evt, o);
    func_02018acc(&evt);
}

extern "C" void func_020241ec(Act *o) {
    if (o->timer > 0) {
        o->timer--;
    }
    o->other = 0;
    Ent *e   = func_02086e18(data_0213e580, o->ent, 2, -1, Fx32(0x15f9000), -1, 1);
    if (e != 0) {
        s32 st = data_0213e434->sims[e->id].state;
        if (st == 3 || st == 5 || st == 0 || st == 10 || st == 1) {
            if (func_0204cbb4(0, 1000) <= 5 && o->val < 10 && o->timer <= 0) {
                func_02022d40(o, e);
                o->timer = 100;
                return;
            }
        }
    }
    if (!func_01ffaf28(o->ent->queue, 10, o)) {
        Wander(o);
    }
    Vec3 d = o->ent->GetPos() - data_0213e580->player->GetPos();
    if (func_01ffc22c(d) <= Fx32(0xe1000) && !func_01ffaf28(data_0213e580->player->queue, 0x21, o)) {
        if (!(data_0213e434->flags & 0x20)) {
            func_020230f4(o);
        } else if (func_020235a0(o) != 1 && func_020235a0(o) != 5) {
            func_02023bc8(o);
        } else {
            func_02023d24(o);
        }
        return;
    }
    o->val--;
    if (o->val <= 0) {
        o->val = 0;
    }
    if (func_01ffc22c(d) <= Fx32(0x9c4000)) {
        Fx32 ang = d.AngY();
        ang.v += data_027e111c.v;
        Fx32 cur = o->ent->rot.y;
        ang      = Wrap(ang);
        cur      = Wrap(cur);
        if (cur - ang < data_027e1130 * Fx32(0x3000) && cur - ang > -data_027e1130 * Fx32(0x3000)) {
            if (func_02021508(o, 10, 1)) {
                return;
            }
        }
    }
    if (data_0213e580->player->anim == 0x3f || data_0213e580->player->anim == 0x42) {
        if (func_01ffc22c(d) <= Fx32(0x7e9000)) {
            if (func_02021508(o, 2, 1)) {
                return;
            }
        }
    }
    func_02023620(o);
}
