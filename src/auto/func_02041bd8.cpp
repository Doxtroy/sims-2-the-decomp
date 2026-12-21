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
    bool operator<(const Fx32 &b) const {
        return v < b.v;
    }
    bool operator>(const Fx32 &b) const {
        return v > b.v;
    }
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(const Fx32 &b) {
        v -= b.v;
        return *this;
    }
    s32 Raw() const {
        return v;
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
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
};

struct Mtx44;

extern "C" {
void func_020f57b4(Mtx44 *);
void func_020f5b94(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Vec3 *);
void func_01ffb98c(Vec3 *, Mtx44 *, Vec3 *);
s32 func_020f6118(s32, s32);
s64 func_0210f908(s64, s64);
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        func_020f57b4(this);
    }
    void Scale(const Vec3 &s) {
        func_020f5b94(this, this, s.x.v, s.y.v, s.z.v);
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

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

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

struct Game {
    u8 pad0[0xf8];
    Actor *player;
};

struct Cam {
    u8 pad0[0x23c];
    Vec3 *src;
    u8 pad240[0x264 - 0x240];
    s32 state;
    s32 prev;
    u8 pad26c[0x2b0 - 0x26c];
    Fx32 yaw;
};

extern "C" {
extern Game *data_0213e580;
extern Cam data_02139fb4;
void func_020bb50c(Cam *);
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

static inline Fx32 RadToDeg(Fx32 a) {
    return Fx32(func_0210f908((s64) a.v * 0xb4000, 0x3243));
}

extern "C" void func_02041bd8(void) {
    Vec3 v(0, 0, 0xa000);
    Vec3 out;
    func_01ffb98c(&out, data_0213e580->player->GetMtx(), &v);
    Vec2 d(0, 0);
    d.x                 = out.x - data_0213e580->player->pos.x;
    d.y                 = out.z - data_0213e580->player->pos.z;
    Fx32 ang            = Atan2(d.y, d.x);
    ang                 = Wrap(ang);
    data_02139fb4.yaw   = RadToDeg(ang);
    data_02139fb4.src   = &data_0213e580->player->pos;
    data_02139fb4.prev  = data_02139fb4.state;
    data_02139fb4.state = 9;
    func_020bb50c(&data_02139fb4);
}
