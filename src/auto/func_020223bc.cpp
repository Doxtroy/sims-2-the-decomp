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
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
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
    u8 pad8[0x78 - 8];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[0x1f8 - 0xdd];
    u16 f1f8;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Act {
    u8 pad0[4];
    Ent *ent;
};

/* event 0x21: built by func_020276c8 */
struct Evt21 {
    u8 base[0x10];
    Ent *src;
    u16 kind;
    Ent *target;
};

/* event 0x10: built by func_02019cdc */
struct Evt10 {
    u8 base[0x10];
    u8 pad10[0x25 - 0x10];
    u8 f25;
    u8 pad26[2];
    Ent *target;
    Ent *src;
};

/* event 0x1b: built by func_0201ca08 */
struct Evt1b {
    u8 base[0x10];
    Vec3 pos;
    Ent *f1c;
    Ent *f20;
    Fx32 dist;
    Fx32 speed;
    u16 anim;
    u8 f2e;
    u8 f2f;
    u8 pad30[4];
};

/* event 0x1e: built by func_02019684 */
struct Evt1e {
    u8 base[0x10];
    Ent *target;
    u8 pad14[4];
};

/* event 0x22: built by func_0201d56c */
struct Evt22 {
    u8 base[0x10];
    u8 pad10[4];
    Ent *src;
    u8 pad18[8];
    Ent *target;
};

/* event 3: built by func_0201d124 */
struct Evt3 {
    u8 base[0x10];
    s32 sound;
    u8 pad14[0x30 - 0x14];
    u16 anim;
    u8 pad32;
    u8 f33;
    u8 pad34[8];
};

/* event 8: built by func_020269b4 */
struct Evt8 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 time;
    u8 pad1e[0x4c - 0x1e];
};

struct World;

extern "C" {
extern World *data_0213e580;
void *func_0204688c(s32, s32, s32);
Ent *func_02014c30(void *, s32);
void func_020824a4(Ent *, s32, s32);
void func_020873e4(World *, Ent *);
void func_020276c8(Evt21 *);
void func_020269b4(Evt8 *);
void func_02019cdc(Evt10 *);
void func_0201ca08(Evt1b *);
void func_02019684(Evt1e *);
void func_0201d56c(Evt22 *);
void func_0201d124(Evt3 *);
void func_020117e8(Ent *, s32, void *, Act *);
void func_0208220c(Vec3 *);
s32 func_02021fd4(Act *, s32);
void func_02018acc(void *);

void func_020223bc(Act *self) {
    Evt21 e21;
    Evt10 e10;
    Evt1b e1b;
    Evt1e e1e;
    Evt22 e22;
    Evt3 e3;
    Evt8 e8;
    Ent *t;

    t = (Ent *) func_0204688c(0x214, 3, 4);
    if (t != 0) {
        t = func_02014c30(t, 0x11a);
    }
    t->f1f8 &= ~0x40;
    t->flags &= ~0x20000;
    t->SetPos(self->ent->GetPos());
    func_020824a4(t, 0, -1);
    func_020873e4(data_0213e580, t);
    self->ent->f1f8 &= ~0x40;
    self->ent->flags &= ~0x800000;
    func_020276c8(&e21);
    func_020269b4(&e8);
    e21.src    = self->ent;
    e21.kind   = 0x27;
    e21.target = t;
    func_020117e8(t, 0x21, &e21, 0);
    e8.time = 600;
    func_020117e8(t, 8, &e8, 0);
    func_02019cdc(&e10);
    func_0201ca08(&e1b);
    func_02019684(&e1e);
    func_0201d56c(&e22);
    func_0201d124(&e3);
    func_020117e8(self->ent, 0x1e, &e1e, self);
    e1e.target = t;
    func_020117e8(self->ent, 0x1e, &e1e, self);
    e1b.f20 = t;
    e1b.speed *= Fx32(0x6000);
    e1b.anim = 3;
    e1b.dist = Fx32(0xa000);
    func_0208220c(&e1b.pos);
    func_020117e8(self->ent, 0x1b, &e1b, self);
    e22.src    = self->ent;
    e22.target = t;
    func_020117e8(self->ent, 0x22, &e22, self);
    e3.anim  = 0x7c;
    e3.f33   = 1;
    e3.sound = -1;
    func_020117e8(self->ent, 3, &e3, self);
    e3.f33   = 0;
    e3.anim  = 0x7b;
    e3.sound = func_02021fd4(self, 2);
    func_020117e8(self->ent, 3, &e3, self);
    e10.target = t;
    e10.src    = self->ent;
    e10.f25    = 1;
    func_020117e8(self->ent, 0x10, &e10, self);
    e1b.f20 = 0;
    e1b.f1c = t;
    e1b.f2f = 1;
    e1b.f2e = 1;
    e1b.speed *= Fx32(0x400);
    e1b.anim = 0x3f;
    e1b.dist = Fx32(0x4000);
    func_020117e8(self->ent, 0x1b, &e1b, self);
    e1b.f2f  = 0;
    e1b.f2e  = 0;
    e1b.dist = Fx32(0xf000);
    e1b.f20  = t;
    e1b.speed *= Fx32(0x6000);
    e1b.anim = 3;
    e1b.f1c  = self->ent;
    func_020117e8(self->ent, 0x1b, &e1b, self);
    e3.anim  = 0x7a;
    e3.f33   = 1;
    e3.sound = -1;
    func_020117e8(self->ent, 3, &e3, self);
    e3.f33   = 0;
    e3.sound = func_02021fd4(self, 3);
    e3.anim  = 0x79;
    func_020117e8(self->ent, 3, &e3, self);
    func_02018acc(&e3);
    func_02018acc(&e22);
    func_02018acc(&e1e);
    func_02018acc(&e1b);
    func_02018acc(&e10);
    func_02018acc(&e8);
    func_02018acc(&e21);
}
}
