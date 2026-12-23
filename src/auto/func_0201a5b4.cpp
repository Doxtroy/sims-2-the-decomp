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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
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
};

struct Box {
    s32 v[6];
};

/* sweep result: t == 2.0 means nothing was hit */
struct Hit {
    s32 f0;
    s32 f4;
    Fx32 t;
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 kind;
    u8 pade[2];
    Vec3 f10;
    u8 pad1c[0x78 - 0x1c];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x48];
    u8 f128[4];
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Slot {
    u8 pad0[0x24];
    s32 f24;
    u8 flags;
    u8 pad29[3];
};

struct Game {
    u8 pad0[0x21dc];
    Slot slots[57];
    u8 pad2ba8[0x41f8 - 0x2ba8];
    u8 f41f8[4];
};

struct Room {
    u8 pad0[0x38];
    void *grid;
};

struct World {
    u8 pad0[0xfc];
    Room *room;
};

/* idle event: built by func_02019498 */
struct IdleEvt {
    u8 pad0[0x10];
    u8 f10;
    u8 f11;
    s32 f14;
    s32 f18;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x13 - 8];
    u8 f13;
    u8 pad14[0x3c - 0x14];
    u8 f3c;
    u8 f3d;
    u8 pad3e[0x4c - 0x3e];
    s32 timer;
    u8 pad50[4];
    Vec3 last;
    Ent *near;
};

extern "C" {
extern Game *data_0213e434;
extern World *data_0213e580;
s32 func_01ffaf28(void *, s32, s32);
s32 func_020730b4(void *);
s32 func_02064644(Game *, s32);
Ent *func_02086e18(World *, Ent *, s32, s32, Fx32, s32, s32);
s32 func_0204cbb4(s32, s32);
void func_020d9b00(Box *, const Vec3 &, const Vec3 &);
void func_01ffc54c(void *, Box *, Vec3 *, Hit *);
void func_02018af8(void *, s32, Ent *, s32);
Fx32 func_01ffc22c(const Vec3 &);
void func_01ffac40(void *, Act *);
s32 func_0204ca70(s32);
s32 func_0200aac4(Ent *, s32);
void func_02011090(Ent *, s32, s32, s32, s32);
void *func_02019498(IdleEvt *);
void func_020117e8(Ent *, s32, IdleEvt *, Act *);
void func_020117d8(Ent *, s32, IdleEvt *, Act *);
void func_02018acc(void *);
void func_0201aad0(Act *);

void func_0201a5b4(Act *o) {
    if (func_01ffaf28(o->ent->queue, 0xc, 0) != 0 && func_020730b4(data_0213e434->f41f8) == 0 &&
        func_02064644(data_0213e434, 0x26) != 0 && data_0213e434->slots[13].f24 != 0) {
        o->f13 = 1;
    }
    o->near = func_02086e18(data_0213e580, o->ent, -1, -1, 0x384000, -1, 1);
    if (o->near != 0 && o->near->kind == 2 && (data_0213e434->slots[o->near->id].flags & 1) == 0) {
        s32 meet = 0;
        if (func_01ffaf28(o->near->queue, 0xc, 0) != 0 && func_01ffaf28(o->ent->queue, 0xc, 0) != 0) {
            meet = 1;
        } else if (func_01ffaf28(o->near->queue, 0x2a, 0) != 0 && func_01ffaf28(o->ent->queue, 0x2a, 0) != 0) {
            meet = 1;
        } else if ((func_01ffaf28(o->near->queue, 0x2b, 0) != 0 || func_01ffaf28(o->ent->queue, 0x2b, 0) != 0) &&
                   (func_01ffaf28(o->near->queue, 0xc, 0) != 0 || func_01ffaf28(o->ent->queue, 0xc, 0) != 0)) {
            meet = 1;
        }
        if (meet != 0) {
            u16 r = func_0204cbb4(0, 200);
            if (r == 0) {
                Vec3 p(o->ent->GetPos());
                Vec3 d = o->near->GetPos() - o->ent->GetPos();
                Box box;
                Hit hit;
                func_020d9b00(&box, p, Vec3(0x2000, 0x5000, 0x2000));
                func_01ffc54c(data_0213e580->room->grid, &box, &d, &hit);
                if (hit.t == Fx32(0x2000)) {
                    func_02018af8(o->ent->f128, 0x1e, o->near, 2);
                    func_02018af8(o->near->f128, 0x1e, o->ent, 2);
                    return;
                }
            }
        }
    }
    if (o->timer == -1) {
        Vec3 d = o->ent->GetPos() - o->last;
        if (func_01ffc22c(d) <= Fx32(0xf5)) {
            if (o->f3d != 0) {
                func_01ffac40(o->ent->queue, o);
                o->timer = func_0204ca70(100) + 0xf;
                if (o->f3c != 0) {
                    func_02011090(o->ent, func_0200aac4(o->ent, 1), 0, 1, 0);
                } else {
                    func_02011090(o->ent, 0, 0, 1, 0);
                }
                IdleEvt idle;
                func_02019498(&idle);
                idle.f10 = o->f3c;
                if (o->ent->kind == 0xb && o->ent->id == 0x105) {
                    func_020117e8(o->ent, 1, &idle, o);
                } else {
                    func_020117d8(o->ent, 1, &idle, o);
                }
                o->ent->f10 = Vec3(0, 0, 0);
                func_02018acc(&idle);
            } else {
                o->timer = 0;
            }
        }
        o->last.Copy(o->ent->GetPos());
    }
    if (o->timer > 0) {
        o->timer--;
    } else if (o->timer == 0) {
        func_0201aad0(o);
        o->timer = -1;
    }
}
}
