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
    Fx32 operator+(const Fx32 &b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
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
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Mtx44;

extern "C" {
void func_020f57b4(Mtx44 *);
void func_020f5b94(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Vec3 *);
void func_01ffb98c(Vec3 *, Mtx44 *, Vec3 *);
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern Fx32 data_027e1114;
extern Fx32 data_027e1124;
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

struct Obj {
    u8 pad0[0x3c];
    u8 sub[0xac - 0x3c];
    Fx32 ac;
    Fx32 b0;
    u8 padb4[8];
    Fx32 bc;
};

extern "C" {
extern Game *data_0213e580;
void func_ov009_0214b85c(void *, Fx32, Fx32, Fx32);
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

extern "C" void func_ov009_02149b70(Obj *o) {
    Actor *a = data_0213e580->player;
    Vec3 p(0, 0, 0);
    o->bc = Wrap(a->rot.y + data_027e1114);
    Vec3 t;
    Mtx44 *m = a->GetMtx();
    Vec3 off(data_027e1124.v, data_027e1124.v, 0xa000);
    func_01ffb98c(&t, m, &off);
    p     = t;
    o->ac = Fx32(0x267000) - p.z;
    o->b0 = p.x - Fx32(-0x176000);
    func_ov009_0214b85c(o->sub, o->ac, o->b0, o->bc);
}
