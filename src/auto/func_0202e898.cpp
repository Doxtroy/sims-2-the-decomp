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
    u8 pad0[0xA];
    u16 id;
    u8 padC[0x6C];
    Vec3 pos;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Ent {
    u8 pad0[4];
    Vec3 pos;
};

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x20];
    u8 f28[4];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    void *src;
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
};

extern "C" {
void func_020269b4(void *);
void func_020117e8(Actor *, s32, void *, s32);
void func_0202873c(void *);
void func_0201d124(void *);
void func_0201cc34(void *);
void func_02034f48(void *);
void func_02018acc(void *);
void func_02019cdc(void *);
Ent *func_02014eac(Actor *, const Vec3 *);
void func_0201ca08(void *);
extern u8 *data_0213e434;

void func_0202e898(Obj *o, Actor *a) {
    u8 f[0x148];
    s32 id;
    Ent *e;

    func_020269b4(f + 0x100);
    id                   = o->owner->id;
    *(u8 *) (f + 0x11E)  = 3;
    *(s32 *) (f + 0x124) = 3;
    if (id >= 0xC5 && id <= 0xCF) {
        *(s32 *) (f + 0x128) = 2;
    }
    if ((id - 0xB9) & 1) {
        *(s32 *) (f + 0x128) = 0;
    }
    *(u16 *) (f + 0x130) = 0x3D;
    *(u16 *) (f + 0x11C) = 0x1FE;
    *(u8 *) (f + 0x138)  = 1;
    func_020117e8(a, 8, f + 0x100, 0);
    func_0202873c(f + 0x0);
    ((Msg2d *) (f + 0x0))->src  = o->f28;
    ((Msg2d *) (f + 0x0))->kind = 0xF7;
    ((Msg2d *) (f + 0x0))->pos  = a->GetPos();
    func_020117e8(a, 0x2D, f + 0x0, 0);
    func_0201d124(f + 0x28);
    *(u16 *) (f + 0x58)    = 0x29;
    *(Actor **) (f + 0x48) = o->owner;
    *(u8 *) (f + 0x5B)     = 1;
    func_020117e8(a, 3, f + 0x28, 0);
    *(u16 *) (f + 0x58) = 0xC8;
    func_020117e8(a, 3, f + 0x28, 0);
    *(u16 *) (f + 0x58)    = 0x3C;
    *(Actor **) (f + 0x48) = a;
    *(u8 *) (f + 0x5B)     = 0;
    func_020117e8(a, 3, f + 0x28, 0);
    *(u16 *) (f + 0x58)    = 0x28;
    *(Actor **) (f + 0x48) = o->owner;
    *(u8 *) (f + 0x5B)     = 1;
    func_020117e8(a, 3, f + 0x28, 0);
    func_0201cc34(f + 0x64);
    *(s32 *) (f + 0x78)    = 0x800000;
    *(Actor **) (f + 0x74) = a;
    *(u8 *) (f + 0x7C)     = 0;
    func_020117e8(a, 0x36, f + 0x64, 0);
    if (data_0213e434[0x12] != 5) {
        func_02034f48(f + 0x80);
        *(s32 *) (f + 0x90) = 5;
        func_020117e8(a, 0x3D, f + 0x80, 0);
        func_02018acc(f + 0x80);
    }
    func_02019cdc(f + 0x9C);
    ((Msg10 *) (f + 0x9C))->pos = o->owner->GetPos();
    func_020117e8(a, 0x10, f + 0x9C, 0);
    e = func_02014eac(o->owner, &a->pos);
    func_0201ca08(f + 0xCC);
    ((Msg1b *) (f + 0xCC))->speed = Fx32(0x1000);
    ((Msg1b *) (f + 0xCC))->pos   = e->pos;
    ((Msg1b *) (f + 0xCC))->flag  = 1;
    func_020117e8(a, 0x1B, f + 0xCC, 0);
    func_02018acc(f + 0xCC);
    func_02018acc(f + 0x9C);
    func_02018acc(f + 0x64);
    func_02018acc(f + 0x28);
    func_02018acc(f + 0x0);
    func_02018acc(f + 0x100);
}
}
