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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 anim[4];

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetRotY(Fx32 y) {
        Vec3 r(rot.x, y, rot.z);
        if (r == rot) {
            return;
        }
        rot   = r;
        dirty = 1;
    }
};

struct World {
    u8 pad0[0xf8];
    Ent *player;
};

struct Game {
    u8 pad0[0x12];
    u8 f12;
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x20];
    u16 kind;
    u8 pad32[3];
    u8 f35;
    u8 pad36[6];
};

struct Msg21 {
    u8 base[0x10];
    Ent *who;
    u16 kind;
    s32 arg;
};

struct Msg22 {
    u8 base[0x10];
    u16 snd[2];
    u8 pad14[8];
    u16 f1c;
    u8 f1e;
    u8 pad1f[5];
};

struct Msg23 {
    u8 base[0x10];
    u8 pad10[2];
    u16 f12;
    u8 f14;
    u8 pad15[3];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    s32 *src;
};

struct Msg45 {
    u8 base[0x10];
    Ent *who;
    Vec3 pos;
    s32 f20;
};

struct Msg26 {
    u8 base[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg3d {
    u8 base[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg36 {
    u8 base[0x10];
    Ent *who;
    s32 f14;
    u8 f18;
};

struct Msg3e {
    u8 base[0x10];
    Ent *who;
    u16 f14;
    s8 f16;
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    u8 f24;
    u8 pad25[0xb];
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0xc];
    u16 f1c;
    s8 f1e;
    u8 pad1f[5];
    s32 f24;
    s32 f28;
    s32 f2c;
    u16 f30;
    u16 f32;
    u16 f34;
    u8 f36;
    u8 pad37;
    u8 f38;
    u8 pad39[0xf];
};

struct Self {
    void *vt;
    Ent *owner;
    u8 pad8[0x3c - 8];
    u8 f3c;
    u8 pad3d;
    u8 f3e;
    u8 f3f;
    u8 f40;
    u8 f41;
    s8 f42;
    u8 pad43;
    s32 f44;
    s32 f48;
    u8 room;
    s8 f4d;
    u16 f4e;
    u16 f50;
    u16 f52;
    u16 f54;
    u16 f56;
    u16 f58;
    u8 pad5a[2];
    Ent *target;
    u16 snd[2];
    u16 f64;
    u16 f66;
    u16 f68;
    u16 f6a;
    u16 f6c;
    u8 f6e;
    u8 f6f;
    u8 pad70[0x8c - 0x70];
    s32 f8c;
    Ent *prop;
};

extern "C" {
extern World *data_0213e0a8;
extern Game *data_0213df5c;
void func_0201d10c(Msg03 *);
void func_02027708(Msg21 *);
void func_0201d554(Msg22 *);
void func_0201d82c(Msg23 *);
void func_02028774(Msg2d *);
void func_0202add0(Msg45 *);
void func_02026c30(Msg26 *);
void func_02034f7c(Msg3d *);
void func_0201cc1c(Msg36 *);
void func_0202849c(Msg3e *);
void func_020269fc(Msg08 *);
void func_02019ccc(Msg10 *);
void func_020b8c88(void *);
void *func_020468a0(s32, s32, s32);
Ent *func_02014c28(void *, s32);
void func_02011090(Ent *, s32, s32, s32, s32);
void func_020117e8(Ent *, s32, void *, Self *);
void func_02018ac4(void *);

void func_02038bcc(Self *o, s32 mode) {
    Ent *target  = o->target;
    bool changed = false;
    bool travel;
    s32 i;
    Msg03 m3;
    Msg21 m21;
    Msg22 m22;
    Msg23 m23;
    Msg2d m2d;

    func_0201d10c(&m3);
    func_02027708(&m21);
    func_0201d554(&m22);
    func_0201d82c(&m23);
    func_02028774(&m2d);
    func_020b8c88(o->owner->anim);
    o->f8c = -1;
    if (o->room != 6 && o->owner == data_0213e0a8->player && o->room != data_0213df5c->f12) {
        travel = true;
    } else {
        travel = false;
    }
    for (i = 0; i < 2; i++) {
        if (o->snd[i] != 0x14b) {
            changed = true;
        }
    }
    if (o->f6f) {
        Vec3 v(0, 0x4000, -0x4000);
        Msg45 m45;
        func_0202add0(&m45);
        if (target->id == 0x44) {
            v.z = Fx32(0);
        }
        Ent *p = (Ent *) func_020468a0(0x214, 0, 4);
        if (p != NULL) {
            p = func_02014c28(p, 0x149);
        }
        o->prop = p;
        func_02011090(o->prop, 0xc8, 1, 1, 0);
        o->prop->flags &= ~1;
        m45.pos = v;
        m45.who = target;
        func_020117e8(o->prop, 0x45, &m45, 0);
        func_02018ac4(&m45);
    }
    if (o->f3f) {
        Msg26 m26;
        func_02026c30(&m26);
        m26.f10 = 0;
        func_020117e8(o->owner, 0x26, &m26, o);
        func_02018ac4(&m26);
    }
    if (travel) {
        Msg3d m3d;
        func_02034f7c(&m3d);
        m3d.f10 = data_0213df5c->f12;
        func_020117e8(o->owner, 0x3d, &m3d, 0);
        func_02018ac4(&m3d);
    }
    if (changed) {
        func_020117e8(o->owner, 0x22, &m22, o);
    }
    if (o->f3e) {
        m21.who  = o->owner;
        m21.kind = 0x2a;
        func_020117e8(o->owner, 0x21, &m21, o);
    }
    if (o->f40) {
        Msg36 m36;
        func_0201cc1c(&m36);
        m36.f14 = 0x800000;
        m36.f18 = 1;
        func_020117e8(o->owner, 0x36, &m36, 0);
        func_02018ac4(&m36);
    }
    if (mode == 1) {
        m21.kind = 0x2e;
        m21.who  = o->owner;
        func_020117e8(o->owner, 0x21, &m21, o);
    }
    if (o->f6c != 0x135) {
        m3.kind = o->f6c;
        m3.f35  = 1;
        func_020117e8(o->owner, 3, &m3, o);
        if (changed) {
            m23.f12 = o->f6c;
            m23.f14 = 0;
            func_020117e8(o->owner, 0x23, &m23, o);
        }
    }
    if (o->f3e) {
        m21.who  = o->owner;
        m21.kind = 0x2d;
        func_020117e8(o->owner, 0x21, &m21, o);
    }
    if (o->f58 != 0x2a0) {
        m2d.kind = o->f58;
        m2d.src  = 0;
        func_020117e8(o->owner, 0x2d, &m2d, o);
    }
    if (o->f6f) {
        Msg36 m36;
        func_0201cc1c(&m36);
        m36.who = o->prop;
        m36.f14 = 0x82;
        m36.f18 = 1;
        func_020117e8(o->owner, 0x36, &m36, o);
        func_02018ac4(&m36);
    }
    if (o->f4d >= 0) {
        Msg3e m3e;
        func_0202849c(&m3e);
        m3e.who = o->target;
        m3e.f16 = o->f4d;
        m3e.f14 = o->f4e;
        func_020117e8(o->owner, 0x3e, &m3e, o);
        func_02018ac4(&m3e);
    }
    if (o->f56 != 0x2a0) {
        m2d.kind = 0x2a0;
        m2d.src  = &o->f8c;
        func_020117e8(o->owner, 0x2d, &m2d, o);
    }
    if (o->f66 != 0x135) {
        Msg08 m8;
        func_020269fc(&m8);
        m8.f1c = o->f50;
        m8.f38 = o->f41 != 0;
        m8.f2c = o->f52;
        m8.f30 = o->f66;
        m8.f32 = o->f68;
        m8.f34 = o->f6a;
        m8.f36 = o->f6e;
        m8.f1e = o->f42;
        m8.f24 = o->f44;
        m8.f28 = o->f48;
        func_020117e8(o->owner, 8, &m8, o);
        if (changed) {
            m23.f12 = o->f66;
            m23.f14 = 1;
            func_020117e8(o->owner, 0x23, &m23, o);
        }
        func_02018ac4(&m8);
    }
    if (o->f3e) {
        m21.who  = o->owner;
        m21.kind = 0x2c;
        func_020117e8(o->owner, 0x21, &m21, o);
    }
    if (o->f56 != 0x2a0) {
        m2d.kind = o->f56;
        m2d.pos  = o->target->GetPos();
        m2d.src  = &o->f8c;
        func_020117e8(o->owner, 0x2d, &m2d, o);
    }
    if (o->f6f) {
        Msg36 m36;
        func_0201cc1c(&m36);
        m36.who = o->prop;
        m36.f14 = 1;
        m36.f18 = 1;
        func_020117e8(o->owner, 0x36, &m36, o);
        func_02018ac4(&m36);
    }
    if (o->f64 != 0x135) {
        m3.kind = o->f64;
        m3.f35  = 0;
        func_020117e8(o->owner, 3, &m3, o);
    }
    if (mode == 1) {
        m21.kind = 0x2e;
        m21.who  = o->owner;
        func_020117e8(o->owner, 0x21, &m21, o);
    }
    if (o->f3e) {
        m21.who  = o->owner;
        m21.kind = 0x2b;
        func_020117e8(o->owner, 0x21, &m21, o);
    }
    if (o->f54 != 0x2a0) {
        m2d.kind = o->f54;
        m2d.src  = 0;
        func_020117e8(o->owner, 0x2d, &m2d, o);
    }
    if (changed) {
        for (i = 0; i < 2; i++) {
            m22.snd[i] = o->snd[i];
        }
        if (o->f64 != 0x135) {
            m22.f1c = o->f64;
            m22.f1e = 0;
        }
        func_020117e8(o->owner, 0x22, &m22, o);
    }
    if (o->f40) {
        Msg36 m36;
        func_0201cc1c(&m36);
        m36.f14 = 0x800000;
        m36.f18 = 0;
        func_020117e8(o->owner, 0x36, &m36, 0);
        func_02018ac4(&m36);
    }
    if (travel) {
        Msg3d m3d;
        func_02034f7c(&m3d);
        m3d.f10 = o->room;
        func_020117e8(o->owner, 0x3d, &m3d, 0);
        func_02018ac4(&m3d);
    }
    Msg10 m10;
    func_02019ccc(&m10);
    m10.pos = target->GetPos();
    m10.f24 = o->f3c;
    o->owner->SetRotY(o->owner->rot.y + Fx32(0x199));
    func_020117e8(o->owner, 0x10, &m10, o);
    func_02018ac4(&m10);
    func_02018ac4(&m2d);
    func_02018ac4(&m23);
    func_02018ac4(&m22);
    func_02018ac4(&m21);
    func_02018ac4(&m3);
}
}
