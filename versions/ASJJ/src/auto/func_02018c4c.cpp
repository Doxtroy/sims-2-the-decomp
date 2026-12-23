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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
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

/* idle event: built by func_02019490 */
struct IdleEvt {
    u8 pad0[0x10];
    u8 f10;
    u8 f11;
    s32 f14;
    s32 f18;
};

struct Ent {
    u8 pad0[0x10];
    Vec3 f10;
    u8 pad1c[0x78 - 0x1c];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x14c - 0xe0];
    u8 f14c[0x1f8 - 0x14c];
    u16 f1f8 : 1;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    Ent *target;
    Fx32 radius;
};

extern "C" {
Fx32 func_01ffc22c(const Vec3 *);
s32 func_01ffaf28(void *, s32, Act *);
s32 func_01ffaf60(void *, s32, Act *);
void func_01ffabc8(void *, s32, s32);
void *func_0201a48c(WalkEvt *);
void *func_02019490(IdleEvt *);
void func_020117d8(Ent *, s32, void *, Act *);
void func_02018ac4(void *);
void func_020b8e6c(void *);
void func_020b8c88(void *);
void func_02011090(Ent *, s32, s32, s32, s32);
}

extern "C" void func_02018c4c(Act *o) {
    Vec3 d    = o->ent->GetPos() - o->target->GetPos();
    Fx32 dist = func_01ffc22c(&d);
    if (dist < Fx32(0)) {
        dist *= Fx32(-0x1000);
    }
    if (dist >= o->radius * o->radius) {
        if (func_01ffaf28(o->ent->queue, 1, o)) {
            func_01ffabc8(o->ent->queue, 1, 1);
        }
        if (func_01ffaf28(o->ent->queue, 6, o)) {
            if (func_01ffaf60(o->ent->queue, 6, o)) {
                return;
            }
            func_01ffabc8(o->ent->queue, 6, 1);
            WalkEvt walk;
            func_0201a48c(&walk);
            walk.pos.Copy(o->target->GetPos());
            walk.f1c = o->radius;
            walk.f26 = 1;
            func_020117d8(o->ent, 6, &walk, o);
            func_02018ac4(&walk);
        } else {
            WalkEvt walk;
            func_0201a48c(&walk);
            walk.pos.Copy(o->target->GetPos());
            walk.f1c = o->radius;
            walk.f26 = 1;
            func_020117d8(o->ent, 6, &walk, o);
            func_02018ac4(&walk);
        }
    } else {
        if (!func_01ffaf28(o->ent->queue, 1, o)) {
            if (func_01ffaf28(o->ent->queue, 6, o)) {
                func_01ffabc8(o->ent->queue, 6, 1);
            }
            if (o->ent->f1f8 != 1) {
                func_020b8e6c(o->ent->f14c);
                func_020b8c88(o->ent->f14c);
                func_02011090(o->ent, 0, 0, 1, 0);
            }
            o->ent->f10 = Vec3(0, 0, 0);
            IdleEvt idle;
            func_02019490(&idle);
            func_020117d8(o->ent, 1, &idle, o);
            func_02018ac4(&idle);
        } else {
            if (func_01ffaf60(o->ent->queue, 1, o)) {
                return;
            }
            func_01ffabc8(o->ent->queue, 1, 1);
            if (func_01ffaf28(o->ent->queue, 6, o)) {
                func_01ffabc8(o->ent->queue, 6, 1);
            }
            if (o->ent->f1f8 != 1) {
                func_020b8e6c(o->ent->f14c);
                func_020b8c88(o->ent->f14c);
                func_02011090(o->ent, 0, 0, 1, 0);
            }
            o->ent->f10 = Vec3(0, 0, 0);
            IdleEvt idle;
            func_02019490(&idle);
            func_020117d8(o->ent, 1, &idle, o);
            func_02018ac4(&idle);
        }
    }
}
