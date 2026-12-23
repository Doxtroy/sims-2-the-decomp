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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

extern "C" {
s32 func_020f5938(s32);
s32 func_020f5c04(s32, s32);
}

static inline Fx32 Sqrt(Fx32 a) {
    return Fx32(func_020f5938(a.v));
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5c04(y.v, x.v));
}

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3(const Vec3 &b) {
        Copy(b);
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    void Scale(const Fx32 &s) {
        x = x * s;
        y = y * s;
        z = z * s;
    }
    Vec3 &operator*=(const Fx32 &s) {
        Scale(s);
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    Fx32 Pitch() const {
        return Atan2(y, Sqrt(x * x + z * z));
    }
    Fx32 Yaw() const {
        return Atan2(x, z);
    }
};

struct Def {
    u8 pad0[0x2c];
    Fx32 accel;
    Fx32 vy;
    Fx32 vx;
    u8 pad38[4];
    Fx32 vz;
};

struct Shot {
    Vec3 pos;
    Vec3 vel;
    u8 pad18[0x24 - 0x18];
    Vec3 rot;
    Fx32 time;
    Fx32 vy;
    u8 pad38[8];
    Def *def;
};

struct Xform {
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;

    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Actor {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pade[0x78 - 0xe];
    Xform xf;
    u8 pade0[0x128 - 0xe0];
    u8 props[0x148 - 0x128];
    s8 hits;

    const Vec3 &GetPos() const {
        return xf.pos;
    }
    void SetPos(const Vec3 &p) {
        xf.SetPos(p);
    }
};

struct World {
    u8 pad[0xf8];
    Actor *player;
    Actor *GetPlayer() const {
        return player;
    }
};

struct Slot {
    u8 pad[0x2c];
};

struct Quest {
    u8 state;
};

struct Game {
    u8 pad0[0x2160];
    u8 f2158;
    u8 pad2159[0x21dc - 0x2159];
    Slot slots[57];
    u8 pad2ba8[0x2f78 - 0x2ba8];
    Quest quest;
};

struct Pad {
    u16 trig;
    u16 held;
};

extern "C" {
extern Pad *data_0213996c;
extern Game *data_0213df5c;
extern World *data_0213e0a8;
extern s32 data_02139a84;
void func_01ffbf5c(Vec3 *, const Fx32 &);
void func_01ffbe34(Vec3 *, const Fx32 &);
void func_01ffc084(Vec3 *, const Fx32 &);
Fx32 func_01ffc22c(const Vec3 &);
Actor *func_02086d00(World *, Actor *, s32, s32, Fx32, s32, s32);
void func_020d54a8(s32);
s32 func_020646f8(Game *, s32);
void func_02064720(Game *, s32, s32);
void func_02018af0(void *, s32, void *, s32);
void func_02082764(Slot *, u8, s32);
void func_0204811c(s32, s32, s32, s32, s32, s32);
s32 func_02077a1c(Quest *, s32);
}

static inline s32 IsNone(u16 id) {
    return id == 0;
}

/* Per-frame update of a thrown shot. The first frame turns the launch velocity by the stored angles; then the shot
   moves, falls and faces its direction. The player is moved to the shot for a moment to find the nearest actor, which
   takes a hit when it is close enough. Returns 1 when the shot is finished. */
extern "C" s32 func_0204ae4c(Shot *o) {
    if (o->vy == Fx32(0)) {
        Vec3 rot = o->vel;
        o->vy    = o->def->vy;
        o->vel.x = -o->def->vx;
        o->vel.z = -o->def->vz;
        if (data_0213996c->held & 0xf0) {
            Fx32 s;
            s = Fx32(0x6a0);
            if (data_0213df5c->f2158 != 0) {
                s *= Fx32(0x3000);
            }
            o->vel *= s + Fx32(0x1000);
        }
        func_01ffbf5c(&o->vel, rot.y);
        func_01ffbe34(&o->vel, rot.z);
        func_01ffc084(&o->vel, rot.x);
    }
    o->pos.y -= o->vy;
    o->pos.x -= o->vel.x;
    o->pos.z -= o->vel.z;
    o->vy += o->def->accel;
    o->time -= Fx32(0x1000);
    Vec3 dir   = o->vel;
    dir.y      = o->vy;
    o->rot.y   = dir.Yaw();
    o->rot.x   = -dir.Pitch();
    Vec3 saved = data_0213e0a8->GetPlayer()->GetPos();
    data_0213e0a8->GetPlayer()->SetPos(o->pos);
    Actor *a = func_02086d00(data_0213e0a8, data_0213e0a8->GetPlayer(), -1, -1, Fx32(0x384000), -1, 1);
    data_0213e0a8->GetPlayer()->SetPos(saved);
    if (a != 0) {
        Vec3 p(o->pos);
        p.y = Fx32(0);
        Vec3 t(a->GetPos());
        t.y    = Fx32(0);
        Vec3 d = p - t;
        if (func_01ffc22c(d) <= Fx32(0x10000)) {
            if (a->type == 0xb || a->id == 0 || a->id == 0x20 || a->id == 0x21 || a->id == 0x22 || a->id == 0x23 ||
                a->id == 1 || a->id == 0x38) {
                a->hits--;
                if (a->hits == 0) {
                    if (a->id == 0x104) {
                        a->hits = 0x14;
                        func_020d54a8(0x101);
                    } else if (a->id == 0x38 && func_020646f8(data_0213df5c, 0xf) != 0 &&
                               func_020646f8(data_0213df5c, 0x10) == 0) {
                        func_02064720(data_0213df5c, 0x10, 1);
                    } else {
                        a->hits = -1;
                        func_02018af0(a->props, 0x5d, 0, 2);
                    }
                }
            } else if (a->type == 2 && a->id <= 0x17) {
                a->hits--;
                if (a->hits == 0) {
                    a->hits = 0x14;
                    func_020d54a8(0x101);
                    if (IsNone(a->id) != 1) {
                        func_02082764(&data_0213df5c->slots[a->id], 1, 1);
                    }
                    if (a->id == 1 && func_020646f8(data_0213df5c, 0xf) != 0) {
                        if (func_020646f8(data_0213df5c, 0x10) == 0) {
                            func_02064720(data_0213df5c, 0x10, 1);
                            func_0204811c(data_02139a84, 0xc, 1, 0, 0, 0);
                        }
                    } else if (a->id == 0xc && data_0213df5c->quest.state == 3 &&
                               func_02077a1c(&data_0213df5c->quest, 0x1d) != 0) {
                        func_02064720(data_0213df5c, 0x2a, 1);
                    }
                }
            }
            o->time = Fx32(0);
        }
    }
    return (o->time.v >> 12) <= 0;
}
