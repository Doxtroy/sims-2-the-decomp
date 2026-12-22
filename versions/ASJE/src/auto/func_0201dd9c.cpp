/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5d7c(s32, s32);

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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5d7c(v, b.v));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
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
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x.v + b.x.v, (y + b.y).v, (z + b.z).v);
    }
    Vec3 operator*(const Fx32 &s) const {
        return Vec3((x * s).v, (y * s).v, (z * s).v);
    }
    bool operator!=(const Vec3 &b) const {
        bool r = false;
        if (x != b.x || y != b.y || z != b.z) {
            r = true;
        }
        return r;
    }
};

struct Anim {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x1c - 4];
    u8 on;
};

struct Ent {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x90 - 8];
    Vec3 pos;
    u8 pad9c[0xdc - 0x9c];
    u8 dirty;
    u8 paddd[0x130 - 0xdd];
    Anim *anim;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

struct Mgr {
    s32 f0;
    s32 state;
};

struct Game {
    u8 pad[0xdac];
    Mgr *mgr;
};

struct Act {
    u8 pad0[0x13];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Ent *ent;
    Vec3 from;
    Vec3 to;
    s32 f44;
    u8 back;
    u8 f49;
    u8 f4a;
    s32 cnt;
    s32 dur;
    u8 f54;
};

extern "C" {
extern Game *data_02139e64;
void func_02067908(Mgr *, Ent *);
}

static inline void Notify(Ent *e) {
    Mgr *m = data_02139e64->mgr;
    s32 st;
    if (m != 0) {
        st = m->state;
    } else {
        st = 0x32;
    }
    if (st == 0xc) {
        func_02067908(m, e);
    }
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

extern "C" void func_0201dd9c(Act *o) {
    Ent *e = o->ent;
    Vec3 pos(0, 0, 0);
    Fx32 t;
    if (e->anim != 0) {
        if (o->f49 != 0 && e->anim->on != 0) {
            e->anim->on = 0;
            Notify(e);
        }
        if (o->f4a != 0) {
            if (e->anim != 0) {
                e->anim->f1();
            }
            e->anim = 0;
            Notify(e);
        }
    }
    e->flags |= 1;
    o->cnt++;
    t = Fx32(o->cnt << 12) / Fx32(o->dur << 12);
    if (o->back != 0) {
        t = Fx32(0x1000) - t;
    }
    pos = o->to * t + o->from * (Fx32(0x1000) - t);
    Move(e, pos);
    if (o->cnt < o->dur) {
        return;
    }
    if (o->f49 != 0 && e->anim != 0 && e->anim->on == 0) {
        e->anim->on = o->f54;
    }
    o->done = 1;
}
