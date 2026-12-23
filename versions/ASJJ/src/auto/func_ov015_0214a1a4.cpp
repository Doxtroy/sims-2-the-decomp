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
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Part {
    virtual ~Part();
};

struct Actor {
    void *vt;
    u32 flags;
    u8 pad8[8];
    Vec3 pos;
    Actor *held;
    u8 pad20[0x110];
    Part *part;
    u8 pad134[0x18];
    u8 anim[0xc8];
};

struct Msg {
    u8 raw[0x1c];
    u16 f1c;
    u8 raw2[0x2e];
};

union ArgA {
    s32 raw;
    struct {
        u16 list;
        u8 f2;
        u8 f3;
    } s;
};

union ArgB {
    s32 raw;
    struct {
        u16 f0;
        u8 who;
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
    } s;
};

struct Self {
    void *vt;
    u8 pad4[0x20];
    Actor *f24;
    Actor *f28;
    s32 f2c;
    s32 f30;
    u16 f34;
    u16 f36;
    u16 f38;
    u16 f3a;
    u8 f3c;
    u8 f3d;
    u8 f3e;
    u8 f3f;
    u8 f40;
    u8 f41;
    u8 f42;
};

struct World {
    u8 pad0[0xf8];
    Actor *player;
};

extern "C" {
void func_02046b38(void *, s32, void *, s32, s32);
void func_0200fb30(Actor *, s32, s32);
void func_020b8e6c(void *);
void func_02011090(Actor *, s32, s32, s32, s32);
s32 func_020730a4(void *);
s32 func_020646f8(void *, s32);
void func_020269fc(void *);
void func_020117e8(Actor *, s32, void *, s32);
void func_02011080(Actor *, Actor *, s32);
void func_02018ac4(void *);
void func_020d54a8(s32);
void *func_020468a0(s32, s32, s32);
Actor *func_02014c28(void *, s32);
extern u8 data_ov015_0214a518[];
extern u8 *data_0213df5c;
extern World *data_0213e0a8;
extern s32 data_027e0000;

Self *func_ov015_0214a1a4(Self *self, Actor *actor, s32 a, s32 b) {
    Actor *p;

    func_02046b38(self, 0xe, actor, a, b);
    self->vt  = data_ov015_0214a518;
    self->f30 = 0;
    self->f42 = 0;

    ArgA pa;
    ArgB pb;
    pa.raw    = a;
    pb.raw    = b;
    self->f34 = pa.s.list;
    self->f3d = pa.s.f2;
    self->f3e = pa.s.f3;
    self->f3c = pb.s.who;
    self->f38 = pb.s.f0;
    self->f3f = pb.s.b0;
    self->f36 = 0;
    self->f40 = pb.s.b1;
    self->f41 = pb.s.b2;
    self->f3a = 1;

    if (actor == 0) {
        self->f24 = 0;
    } else {
        self->f24 = actor;
        func_0200fb30(self->f24, 1, 0);
        self->f24->pos = Vec3(0, 0, 0);
        func_020b8e6c(self->f24->anim);
        func_02011090(self->f24, 0, 1, 1, 0);
    }

    if (self->f3c != 0x3f) {
        if (self->f3c != 0xd || func_020730a4(data_0213df5c + 0x4200) != 0 || func_020646f8(data_0213df5c, 0x26) == 0) {
            self->f28 = *(Actor **) (data_0213df5c + self->f3c * 0x2c + 0x2208);
            if (self->f28 != 0) {
                Msg msg;
                func_020269fc(&msg);
                msg.f1c = 0;
                func_020117e8(self->f28, 8, &msg, 0);
                func_02011080(self->f28, data_0213e0a8->player, 0);
                func_02018ac4(&msg);
            }
        }
    } else {
        self->f28 = 0;
    }

    if (self->f3f == 1) {
        func_020d54a8(0xc7);
        if (data_027e0000 == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
        func_02011090(data_0213e0a8->player, 0x24, 0, 1, 0);
        if (data_0213e0a8->player->held != 0) {
            data_0213e0a8->player->held->flags |= 0x82;
            if (data_0213e0a8->player->held->part != 0) {
                delete data_0213e0a8->player->held->part;
                data_0213e0a8->player->held->part = 0;
            }
        }
        p = (Actor *) func_020468a0(0x214, 3, 4);
        if (p != 0) {
            p = func_02014c28(p, 0xfd);
        }
        data_0213e0a8->player->held = p;
        data_0213e0a8->player->held->flags &= ~4;
        if (data_027e0000 == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
    }
    return self;
}
}
