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
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xC8];
    u8 anim[4];
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Ent {
    u8 pad0[4];
    Vec3 pos;
};

struct World {
    u8 pad0[0xF8];
    Actor *player;
};

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x20];
    Actor *target;
    u8 state;
    u8 pad2d[3];
    u8 f30[4];
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x14];
    s32 f24;
    u8 pad28[8];
    u16 kind;
    u8 pad32[3];
    u8 f35;
    u8 pad36[6];
};

struct Msg21 {
    u8 base[0x10];
    Actor *who;
    u16 kind;
    u8 pad16[2];
    s32 arg;
};

struct Msg22 {
    u8 base[0x10];
    u16 f10;
    u16 f12;
    u8 pad14[0x10];
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[0x14];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[6];
    u8 flag;
    u8 pad2f[5];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    void *src;
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0xC];
    u16 f1c;
    u8 f1e;
    u8 pad1f[5];
    s32 f24;
    u8 pad28[4];
    s32 f2c;
    u16 f30;
    u8 pad32[0x1A];
};

extern "C" {
void func_0201d124(void *);
void func_020276c8(void *);
void func_0201d56c(void *);
void func_020269b4(void *);
void func_02019cdc(void *);
void func_0201ca08(void *);
void func_0202873c(void *);
void func_020b9154(void *);
void func_020b9338(void *);
void func_020117e8(Actor *, s32, void *, void *);
Ent *func_02014eac(Actor *, const Vec3 *);
void func_02018acc(void *);
extern World *data_0213e580;

void func_02038518(Obj *o) {
    Msg03 m3;
    Msg21 m21;
    Msg22 m22;
    Msg08 m8;
    Msg10 m10;
    Msg1b m1b;
    Msg2d m2d;

    func_0201d124(&m3);
    func_020276c8(&m21);
    func_0201d56c(&m22);
    func_020269b4(&m8);
    func_02019cdc(&m10);
    func_0201ca08(&m1b);
    func_0202873c(&m2d);
    func_020b9154(o->owner->anim);
    func_020b9338(o->owner->anim);
    m21.who  = o->owner;
    m21.kind = 0x2D;
    m21.arg  = 0;
    func_020117e8(o->owner, 0x21, &m21, 0);
    m21.who  = o->target;
    m21.kind = 0x20;
    m21.arg  = 0x88;
    func_020117e8(o->owner, 0x21, &m21, 0);
    m22.f10 = 0x14B;
    m22.f12 = 0x14B;
    func_020117e8(o->owner, 0x22, &m22, 0);
    switch (o->state) {
        case 0:
            m3.f35  = 0;
            m3.kind = 0x11;
            func_020117e8(o->owner, 3, &m3, 0);
            m2d.kind = 0x2A0;
            m2d.src  = o->f30;
            func_020117e8(o->owner, 0x2D, &m2d, 0);
            m8.f1c = 0x3C;
            m8.f2c = 0;
            m8.f30 = 0x10;
            m8.f1e = 1;
            m8.f24 = 1;
            func_020117e8(o->owner, 8, &m8, o);
            m2d.pos  = o->owner->GetPos();
            m2d.kind = 1;
            func_020117e8(o->owner, 0x2D, &m2d, 0);
            m3.kind = 0xF;
            func_020117e8(o->owner, 3, &m3, 0);
            m22.f10 = 0x108;
            m22.f12 = 0x107;
            func_020117e8(o->owner, 0x22, &m22, 0);
            break;
        case 1:
            m3.f35  = 0;
            m3.f24  = 0;
            m3.kind = 0x53;
            func_020117e8(o->owner, 3, &m3, 0);
            if (o->owner == data_0213e580->player) {
                m21.who  = o->owner;
                m21.kind = 0x2C;
                m21.arg  = 0;
                func_020117e8(o->owner, 0x21, &m21, 0);
            }
            m22.f10 = 0x106;
            func_020117e8(o->owner, 0x22, &m22, 0);
            break;
    }
    m3.kind = 0x15;
    m3.f24  = -1;
    func_020117e8(o->owner, 3, &m3, 0);
    m3.kind = 0x52;
    func_020117e8(o->owner, 3, &m3, 0);
    m21.who  = o->target;
    m21.kind = 0x20;
    m21.arg  = 0x87;
    func_020117e8(o->owner, 0x21, &m21, 0);
    m10.pos = o->target->GetPos();
    func_020117e8(o->owner, 0x10, &m10, o);
    m1b.speed = Fx32(0x1000);
    m1b.flag  = 1;
    m1b.pos   = func_02014eac(o->target, &o->owner->pos)->pos;
    func_020117e8(o->owner, 0x1B, &m1b, o);
    func_02018acc(&m2d);
    func_02018acc(&m1b);
    func_02018acc(&m10);
    func_02018acc(&m8);
    func_02018acc(&m22);
    func_02018acc(&m21);
    func_02018acc(&m3);
}
}
