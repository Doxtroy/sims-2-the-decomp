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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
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

struct Ent {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[4];
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct World {
    u8 pad0[0xf8];
    Ent *player;
};

/* run event: built by func_0201c990 */
struct RunEvt {
    u8 pad0[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 radius;
    Fx32 speed;
    u16 anim;
    u8 pad2e[6];
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    s8 val;
    u8 pad29[3];
    u8 moved;
    u8 pad2d[3];
    Vec3 last;
};

extern "C" {
extern World *data_0213e440;
extern u32 *data_0213e2f4;
Fx32 func_01ffc22c(const Vec3 &);
s32 func_01ffaf28(void *, s32, Act *);
void func_01ffac40(void *, Act *);
void *func_0201c990(RunEvt *);
void func_020117d8(Ent *, s32, void *, Act *);
void func_02018acc(void *);
s32 func_02023528(Act *);
void func_02023b50(Act *);
}

extern "C" void func_020235a8(Act *o) {
    if (func_01ffc22c(data_0213e440->player->GetPos() - o->last) >= Fx32(0x271000)) {
        if (func_01ffc22c(data_0213e440->player->GetPos() - o->ent->GetPos()) <= Fx32(0x9c4000)) {
            if (func_01ffaf28(o->ent->queue, 0x1b, o)) {
                o->moved = 1;
            }
        }
    }
    if (!(*data_0213e2f4 & 0x20)) {
        if (o->val >= 0x13 || (o->moved && o->val >= 9)) {
            if (func_01ffaf28(o->ent->queue, 0x1b, o) && !o->moved) {
                return;
            }
            func_01ffac40(o->ent->queue, o);
            RunEvt evt;
            func_0201c990(&evt);
            evt.anim = 0x3f;
            evt.speed *= Fx32(0x2000);
            evt.pos.Copy(data_0213e440->player->GetPos());
            evt.radius = Fx32(0x5000);
            func_020117d8(o->ent, 0x1b, &evt, o);
            o->last.Copy(evt.pos);
            o->moved = 0;
            func_02018acc(&evt);
        } else if (o->val >= 9 || o->moved) {
            if (func_01ffaf28(o->ent->queue, 0x1b, o) && !o->moved) {
                return;
            }
            func_01ffac40(o->ent->queue, o);
            RunEvt evt;
            func_0201c990(&evt);
            evt.anim = 3;
            evt.pos.Copy(data_0213e440->player->GetPos());
            evt.radius = Fx32(0x5000);
            func_020117d8(o->ent, 0x1b, &evt, o);
            o->last.Copy(evt.pos);
            o->moved = 0;
            func_02018acc(&evt);
        }
    } else {
        if (o->val >= 0x13 && func_02023528(o) != 1 && func_02023528(o) != 5) {
            func_02023b50(o);
        } else if (o->val >= 9 && !func_01ffaf28(o->ent->queue, 0x1b, o)) {
            func_01ffac40(o->ent->queue, o);
            RunEvt evt;
            func_0201c990(&evt);
            evt.speed *= Fx32(0x2000);
            evt.anim   = 0x3f;
            Vec3 d     = data_0213e440->player->GetPos() - o->ent->GetPos();
            evt.pos    = o->ent->GetPos() - d;
            evt.radius = Fx32(0x5000);
            if (func_02023528(o) == 1 || func_02023528(o) == 5) {
                evt.pos.Copy(data_0213e440->player->GetPos());
            }
            func_020117d8(o->ent, 0x1b, &evt, o);
            o->last.Copy(evt.pos);
            o->moved = 0;
            func_02018acc(&evt);
        }
    }
}
