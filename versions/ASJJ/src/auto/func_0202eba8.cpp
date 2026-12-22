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
void func_02027708(void *);
void func_020117e8(Actor *, s32, void *, s32);
void func_0201d10c(void *);
void func_0201cc1c(void *);
void func_0202849c(void *);
void func_02028774(void *);
void func_020269fc(void *);
void func_02019ccc(void *);
Ent *func_02014ea4(Actor *, const Vec3 *);
void func_0201c9f0(void *);
void func_02018ac4(void *);
extern u8 *data_0213df5c;

void func_0202eba8(Obj *o, Actor *a) {
    u8 f[0x160];
    Ent *e;

    func_02027708(f + 0x0);
    *(u16 *) (f + 0x14)    = 0x15;
    *(Actor **) (f + 0x10) = o->owner;
    func_020117e8(a, 0x21, f + 0x0, 0);
    func_0201d10c(f + 0x1C);
    *(u16 *) (f + 0x4C)    = 0x27;
    *(Actor **) (f + 0x3C) = o->owner;
    *(u8 *) (f + 0x4F)     = 1;
    func_020117e8(a, 3, f + 0x1C, 0);
    func_0201cc1c(f + 0x58);
    *(s32 *) (f + 0x6C)    = 0x800000;
    *(Actor **) (f + 0x68) = a;
    func_020117e8(a, 0x36, f + 0x58, 0);
    *(u16 *) (f + 0x4C)    = 0x3E;
    *(Actor **) (f + 0x3C) = a;
    *(u8 *) (f + 0x4F)     = 0;
    func_020117e8(a, 3, f + 0x1C, 0);
    *(u16 *) (f + 0x4C)    = 0x2A;
    *(Actor **) (f + 0x3C) = o->owner;
    *(u8 *) (f + 0x4F)     = 1;
    func_020117e8(a, 3, f + 0x1C, 0);
    func_0202849c(f + 0x74);
    *(Actor **) (f + 0x84) = o->owner;
    *(u8 *) (f + 0x8A)     = 0;
    *(u16 *) (f + 0x88)    = 0xB9;
    func_020117e8(a, 0x3E, f + 0x74, 0);
    func_02028774(f + 0x8C);
    ((Msg2d *) (f + 0x8C))->src = o->f28;
    func_020117e8(a, 0x2D, f + 0x8C, 0);
    func_020269fc(f + 0x118);
    *(u16 *) (f + 0x148) = 0x3D;
    *(s16 *) (f + 0x134) = 0x78 - data_0213df5c[0x67] * 6;
    func_020117e8(a, 8, f + 0x118, 0);
    ((Msg2d *) (f + 0x8C))->kind = 5;
    ((Msg2d *) (f + 0x8C))->pos  = a->GetPos();
    func_020117e8(a, 0x2D, f + 0x8C, 0);
    *(u16 *) (f + 0x4C)    = 0x27;
    *(Actor **) (f + 0x3C) = o->owner;
    *(u8 *) (f + 0x4F)     = 1;
    func_020117e8(a, 3, f + 0x1C, 0);
    *(u16 *) (f + 0x4C)    = 0x3C;
    *(Actor **) (f + 0x3C) = a;
    *(u8 *) (f + 0x4F)     = 0;
    func_020117e8(a, 3, f + 0x1C, 0);
    *(u16 *) (f + 0x4C)    = 0x28;
    *(Actor **) (f + 0x3C) = o->owner;
    *(u8 *) (f + 0x4F)     = 1;
    func_020117e8(a, 3, f + 0x1C, 0);
    *(s32 *) (f + 0x6C)    = 0x800000;
    *(Actor **) (f + 0x68) = a;
    *(u8 *) (f + 0x70)     = 0;
    func_020117e8(a, 0x36, f + 0x58, 0);
    func_02019ccc(f + 0xB4);
    ((Msg10 *) (f + 0xB4))->pos = o->owner->GetPos();
    func_020117e8(a, 0x10, f + 0xB4, 0);
    e = func_02014ea4(o->owner, &a->pos);
    func_0201c9f0(f + 0xE4);
    ((Msg1b *) (f + 0xE4))->speed = Fx32(0x1000);
    ((Msg1b *) (f + 0xE4))->pos   = e->pos;
    ((Msg1b *) (f + 0xE4))->flag  = 1;
    func_020117e8(a, 0x1B, f + 0xE4, 0);
    func_02018ac4(f + 0xE4);
    func_02018ac4(f + 0xB4);
    func_02018ac4(f + 0x118);
    func_02018ac4(f + 0x8C);
    func_02018ac4(f + 0x74);
    func_02018ac4(f + 0x58);
    func_02018ac4(f + 0x1C);
    func_02018ac4(f + 0x0);
}
}
