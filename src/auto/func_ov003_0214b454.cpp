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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Fx32 &a, const Fx32 &b, const Fx32 &c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(Fx32 ax, Fx32 ay, Fx32 az, int) {
        Set(ax, ay, az);
    }
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

extern "C" {
extern Fx32 data_027e1104;
}

struct Cam {
    Vec3 pos;
    Vec3 tgt;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    u8 pad65[0x24c - 0x65];
    Vec3 f24c;
    Vec3 f258;
    s32 state;
    s32 prev;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Set(p.x, p.y, p.z);
            dirty = 1;
        }
    }
    void SetTarget(const Vec3 &p) {
        if (!(p == tgt)) {
            tgt.Set(p.x, p.y, p.z);
            dirty = 1;
        }
    }
    void SetF258(const Vec3 &v) {
        f258 = v;
    }
    void SetTargetXYZ(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        Vec3 t;
        t.Set(ax, ay, az);
        if (!(t == tgt)) {
            tgt.Set(t.x, t.y, t.z);
            dirty = 1;
        }
    }
};

struct Spr {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Game {
    u8 pad0[0x100];
    u8 f100[4];
};

struct Self {
    u8 pad0[0x50];
    Spr *a;
    Spr *b;
    u8 pad58[0x5c - 0x58];
    Vec3 pos;
};

extern "C" {
void func_020d544c(s32);
void func_020bc9f8(void *, s32, s32);
void func_0203d0a4(s32);
void func_0203cec4(s32);
void func_020bb50c(Cam *);
void func_02085df8(void *, s32);
void func_ov003_0214ab4c(Self *);
void *func_0204688c(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02016708(Spr *, void *);
void func_02049b00(Spr *, s32);
void func_0203cfb0(s32);
void func_ov003_0214a5cc(Self *);
void func_ov003_0214a7c4(Self *);
extern s32 data_027e0000;
extern void *data_0213f98c;
extern Cam data_02139fb4;
extern Game *data_0213e580;
extern u8 data_ov003_0214f7a0[];
extern u8 data_ov003_0214f7a8[];

void func_ov003_0214b454(Self *self) {
    void *p;

    func_020d544c(3);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_020bc9f8(data_0213f98c, 3, 0x3000);
    func_0203d0a4(0);
    func_0203cec4(0x1000);
    *(volatile u16 *) 0x04000008 = (*(volatile u16 *) 0x04000008 & ~3) | 1;
    Vec3 a(0, 0, 0);
    data_02139fb4.f24c = a;
    Vec3 b(data_027e1104, data_027e1104, data_027e1104);
    data_02139fb4.SetF258(b);
    data_02139fb4.prev  = data_02139fb4.state;
    data_02139fb4.state = 1;
    func_020bb50c(&data_02139fb4);
    if (self->pos != data_02139fb4.pos) {
        data_02139fb4.pos.Set(self->pos.x, self->pos.y, self->pos.z);
        data_02139fb4.dirty = 1;
    }
    Vec3 t(Fx32(-0xd6), data_027e1104, data_027e1104, 0);
    data_02139fb4.SetTarget(t);
    func_02085df8(data_0213e580->f100, 0x21);
    func_ov003_0214ab4c(self);
    p = func_0204688c(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    self->a = (Spr *) p;
    func_02016708(self->a, data_ov003_0214f7a0);
    self->a->flags |= 0x20010;
    self->a->x = Fx32(0);
    self->a->y = Fx32(0xbf000);
    p          = func_0204688c(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    self->b = (Spr *) p;
    func_02016708(self->b, data_ov003_0214f7a8);
    self->b->flags |= 0x20010;
    self->b->x = Fx32(0xff000);
    self->b->y = Fx32(0xbf000);
    func_02049b00(self->a, 0);
    func_02049b00(self->b, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_0203cfb0(0);
    func_0203cec4(0x1000);
    func_ov003_0214a5cc(self);
    func_ov003_0214a7c4(self);
}
}
