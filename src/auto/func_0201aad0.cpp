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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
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
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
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
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Mtx44;

extern "C" {
void func_020f57b4(Mtx44 *);
void func_020f5b94(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Vec3 *);
Vec3 func_01ffb98c(Mtx44 *, const Vec3 &);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        func_020f57b4(this);
    }
    void Scale(const Vec3 &s) {
        func_020f5b94(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        func_01ffba84(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 kind;
    u8 pade[0x78 - 0xe];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;
    u8 paddd[3];
    u8 queue[4];

    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
    }
    void SetRotY(Fx32 y) {
        Vec3 r(rot.x, y, rot.z);
        if (r == rot) {
            return;
        }
        rot.Copy(r);
        dirty = 1;
    }
};

/* walk event: built by func_0201a49c */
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

/* look event: built by func_02019cdc */
struct LookEvt {
    u8 pad0[0x10];
    Vec3 pos;
    u8 pad1c[0x30 - 0x1c];
};

struct Game {
    u8 pad0[0xf8];
    Ent *active;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    Vec3 dest;
    Fx32 f34;
    Fx32 f38;
    u8 f3c;
    u8 f3d;
};

extern "C" {
extern Game *data_0213e580;
s32 func_0204cbb4(s32, s32);
s32 func_01ffaf28(void *, s32, Act *);
void func_01ffabc8(void *, s32, s32);
void *func_0201a49c(WalkEvt *);
void *func_02019cdc(LookEvt *);
void func_020117e8(Ent *, s32, WalkEvt *, Act *);
void func_020117d8(Ent *, s32, WalkEvt *, Act *);
void func_02018acc(void *);
}

static inline Fx32 FromInt(s32 i) {
    return Fx32(i << 12);
}

extern "C" void func_0201aad0(Act *o) {
    Fx32 x = FromInt(func_0204cbb4(-100, 100)) * Fx32(0xcc);
    Fx32 z = FromInt(func_0204cbb4(-100, 100)) * Fx32(0xcc);
    Fx32 s = FromInt(func_0204cbb4(1, 100)) * Fx32(0x199);
    if (func_01ffaf28(o->ent->queue, 1, o)) {
        func_01ffabc8(o->ent->queue, 1, 1);
    }
    Vec3 d(x.v, 0, z.v);
    WalkEvt walk;
    LookEvt look;
    d *= s;
    func_0201a49c(&walk);
    o->dest = func_01ffb98c(o->ent->GetMtx(), d);
    walk.pos.Copy(o->dest);
    walk.f20 = o->f38;
    walk.f1c = o->f34;
    walk.f27 = o->f3c;
    if (o->f3d) {
        walk.anim = 3;
    }
    if (o->ent->kind == 0xb && o->ent->id == 0x105) {
        func_020117e8(o->ent, 6, &walk, o);
    } else {
        func_020117d8(o->ent, 6, &walk, o);
    }
    func_02019cdc(&look);
    look.pos.Copy(data_0213e580->active->GetPos());
    o->ent->SetRotY(o->ent->rot.y + Fx32(0x199));
    func_02018acc(&look);
    func_02018acc(&walk);
}
