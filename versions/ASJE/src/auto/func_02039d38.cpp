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
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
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
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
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
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Mtx44;

extern "C" {
void func_020f5678(Mtx44 *);
void func_020f5a58(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Vec3 *);
Vec3 func_01ffb98c(Mtx44 *, const Vec3 &);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        func_020f5678(this);
    }
    void Scale(const Vec3 &s) {
        func_020f5a58(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        func_01ffba84(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    u8 pad0[0x78];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;
    u8 paddd[3];
    u32 bits[4];
    u8 padf0[0x1f8 - 0xf0];
    u16 busy : 1;
    u16 rest : 15;
    u8 pad1fa[4];
    u16 action;

    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
    }
};

struct Icon {
    u8 f0;
    u8 on;
};

struct Self {
    void *vt;
    Ent *player;
    u8 pad8[0x28 - 8];
    Ent *target;
    u8 pad2c[4];
    Icon *icon;
};

struct Game {
    u8 pad0[0x18];
    u8 f18[0x21dc - 0x18];
    u8 slots[0x4530 - 0x21dc];
    u8 f4530[4];
};

struct Keys {
    u16 f0;
    u16 held;
};

struct Msg1e {
    u8 base[0x18];
};

struct Msg47 {
    u8 base[0x34];
};

struct Msg46 {
    u8 base[0x24];
};

struct Msg3 {
    u8 base[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    u16 f30;
    u8 pad32[0x3c - 0x32];
};

extern "C" {
extern void *data_0213e440;
extern Game *data_0213e2f4;
extern Keys *data_02139d4c;
extern Fx32 data_027e1124;
s32 func_02031ec8(Ent *, s32);
Ent *func_02086da0(void *, Ent *, s32, s32, Fx32, s32, s32);
s32 func_01ffaf28(void *, s32, s32);
Fx32 func_01ffc22c(const Vec3 &);
void func_02083c3c(void *);
void func_0205f2d8(void *);
void func_02019684(void *);
void func_0201e15c(void *);
void func_0201dc78(void *);
void func_0201d0ac(void *);
s32 func_020117d8(Ent *, s32, void *, s32);
s32 func_020117e8(Ent *, s32, void *, s32);
void func_02018acc(void *);
void func_020820e0(void *, s32, s32);
void func_02011090(Ent *, s32, s32, s32, s32);
}

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

extern "C" void func_02039d38(Self *self) {
    s32 r = func_02031ec8(self->player, 0);
    Fx32 range;
    range.v      = 0x384000;
    self->target = func_02086da0(data_0213e440, self->player, 0xb, 0x100, range, -1, 1);
    s32 found    = 0;
    range.v      = 0x384000;
    Ent *e       = func_02086da0(data_0213e440, self->player, 2, 0x37, range, -1, 1);
    if (e != 0 && func_01ffaf28(e->bits, 0x1e, 0) == 0) {
        if (self->target != 0) {
            const Vec3 &a = Id(self->target->GetPos());
            const Vec3 &b = Id(e->GetPos());
            Vec3 p        = Id(self->player->GetPos());
            if (func_01ffc22c(a - p) >= func_01ffc22c(b - p)) {
                self->target = e;
                found        = 1;
            }
        } else {
            self->target = e;
            found        = 1;
        }
    }
    if (self->icon != 0) {
        self->icon->on = 0;
    }
    if (self->target != 0) {
        Ent *pl  = self->player;
        Vec3 pos = Id(pl->GetPos());
        Mtx44 *m = pl->GetMtx();
        pos      = func_01ffb98c(m, Vec3(data_027e1124, data_027e1124, Fx32(0x5000)));
        Vec3 d   = self->target->GetPos() - pos;
        if (func_01ffc22c(d) <= Fx32(0x9000) && self->icon != 0) {
            func_02083c3c(data_0213e2f4->f18);
            self->icon->on = 1;
            func_0205f2d8(data_0213e2f4->f4530);
            if (found == 0) {
                Msg1e m1;
                Msg47 m2;
                Msg46 m3;
                func_02019684(&m1);
                func_0201e15c(&m2);
                func_0201dc78(&m3);
                func_020117e8(self->target, 0x47, &m2, func_020117d8(self->target, 0x1e, &m1, 0));
                func_02018acc(&m3);
                func_02018acc(&m2);
                func_02018acc(&m1);
            } else {
                Msg1e m1;
                Msg3 m2;
                func_02019684(&m1);
                func_0201d0ac(&m2);
                m2.f30 = 0x4c;
                m2.f10 = 0xd9;
                func_020117e8(self->target, 0x1e, &m1, 0);
                func_020117e8(self->target, 3, &m2, 0);
                func_02018acc(&m2);
                func_02018acc(&m1);
            }
            self->target = 0;
            if (found != 0) {
                func_020820e0(data_0213e2f4->slots, 0x863, 0x96d);
            }
        }
    }
    u16 k = data_02139d4c->held;
    if ((k & 0xf0) && r != 0) {
        func_02011090(self->player, 0x49, 1, 0, (k & 0x80) ? 1 : 0);
        return;
    }
    Ent *pl = self->player;
    if (pl->action == 0x49 || pl->busy == 1) {
        func_02011090(pl, 0x4a, 1, 1, 0);
    }
}
