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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    void DecRaw(s32 b) {
        v -= b;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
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

struct Obj {
    u8 pad0[0x78];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;

    void SetRotY(Fx32 y) {
        Vec3 r(rot.x, y, rot.z);
        if (r == rot) {
            return;
        }
        rot   = r;
        dirty = 1;
    }
};

struct Self {
    u8 pad0[0x13];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Vec3 dest;
    u16 anim;
    Fx32 step;
    u8 f3c;
    u8 f3d;
    Obj *target;
    Obj *obj;
    u8 first;
};

extern "C" {
void func_02011090(Obj *, s32, s32, s32, u8);
void func_02011080(Obj *, Obj *, s32);
void func_02010f18(Obj *, Vec3 *, s32);
s32 func_020f6118(s32, s32);
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern Fx32 data_027e1118;
extern Fx32 data_027e111c;
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f6118(y.v, x.v));
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < data_027e1104.v) {
        a.v += data_027e110c.v;
    }
    while (a.v > data_027e110c.v) {
        a.v -= data_027e110c.v;
    }
    return a;
}

extern "C" void func_02019888(Self *self) {
    if (self->first) {
        if (self->target) {
            self->dest = self->target->pos;
        }
        if (self->anim != 0x135) {
            func_02011090(self->obj, self->anim, 1, 1, 0);
        }
        self->first = 0;
    }
    Vec2 d(0, 0);
    d.x      = self->dest.x - self->obj->pos.x;
    d.y      = self->dest.z - self->obj->pos.z;
    Fx32 ang = Atan2(d.x, d.y);
    if (self->f3c) {
        ang.DecRaw(data_027e111c.v);
    }
    Fx32 cur   = self->obj->rot.y;
    Fx32 delta = cur - ang;
    delta      = Wrap(delta);
    if (delta.v < 0x23b || delta > Fx32(data_027e110c.v - 0x23b)) {
        cur = ang;
        if (self->f3d) {
            if (self->target) {
                func_02011080(self->obj, self->target, 0);
            } else {
                func_02010f18(self->obj, &self->dest, 0);
            }
        }
        func_02011090(self->obj, 0, 1, 1, 0);
        self->done = 1;
    } else if (delta.v < data_027e1118.v || (delta.v >= data_027e1118.v && delta.v <= data_027e111c.v)) {
        cur -= self->step;
    } else {
        cur += self->step;
    }
    self->obj->SetRotY(cur);
}
