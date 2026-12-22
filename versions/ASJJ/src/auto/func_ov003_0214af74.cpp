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
void func_020d4f38(s32);
void func_020bc52c(void *, s32, s32);
void func_0203d0d8(s32);
void func_0203cef8(s32);
void func_020bb040(Cam *);
void func_02085cd8(void *, s32);
void func_ov003_0214a66c(Self *);
void *func_020468a0(s32, s32, s32);
Spr *func_020170bc(void *, s32);
void func_02016700(Spr *, void *);
void func_02049b14(Spr *, s32);
void func_0203cfe4(s32);
void func_ov003_0214a0ec(Self *);
void func_ov003_0214a2e4(Self *);
extern s32 data_027e0000;
extern void *data_0213f4b4;
extern Cam data_02139a94;
extern Game *data_0213e0a8;
extern u8 data_ov003_0214f2c0[];
extern u8 data_ov003_0214f2c8[];

void func_ov003_0214af74(Self *self) {
    void *p;

    func_020d4f38(3);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_020bc52c(data_0213f4b4, 3, 0x3000);
    func_0203d0d8(0);
    func_0203cef8(0x1000);
    *(volatile u16 *) 0x04000008 = (*(volatile u16 *) 0x04000008 & ~3) | 1;
    Vec3 a(0, 0, 0);
    data_02139a94.f24c = a;
    Vec3 b(data_027e1104, data_027e1104, data_027e1104);
    data_02139a94.SetF258(b);
    data_02139a94.prev  = data_02139a94.state;
    data_02139a94.state = 1;
    func_020bb040(&data_02139a94);
    if (self->pos != data_02139a94.pos) {
        data_02139a94.pos.Set(self->pos.x, self->pos.y, self->pos.z);
        data_02139a94.dirty = 1;
    }
    Vec3 t(Fx32(-0xd6), data_027e1104, data_027e1104, 0);
    data_02139a94.SetTarget(t);
    func_02085cd8(data_0213e0a8->f100, 0x21);
    func_ov003_0214a66c(self);
    p = func_020468a0(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170bc(p, 0);
    }
    self->a = (Spr *) p;
    func_02016700(self->a, data_ov003_0214f2c0);
    self->a->flags |= 0x20010;
    self->a->x = Fx32(0);
    self->a->y = Fx32(0xbf000);
    p          = func_020468a0(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170bc(p, 0);
    }
    self->b = (Spr *) p;
    func_02016700(self->b, data_ov003_0214f2c8);
    self->b->flags |= 0x20010;
    self->b->x = Fx32(0xff000);
    self->b->y = Fx32(0xbf000);
    func_02049b14(self->a, 0);
    func_02049b14(self->b, 0);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_0203cfe4(0);
    func_0203cef8(0x1000);
    func_ov003_0214a0ec(self);
    func_ov003_0214a2e4(self);
}
}
