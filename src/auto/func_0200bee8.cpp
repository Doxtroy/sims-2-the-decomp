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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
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
extern Fx32 data_027e1118;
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

struct Obj {
    s32 f0;
    Vec3 pos;
    u8 pad10[8];
    Vec3 dir;
    void SetPos(const Vec3 &p) {
        pos = p;
    }
};

static inline s32 V(Fx32 x) {
    return x.v;
}
static inline bool Lt(s32 a, Fx32 b) {
    return a < b.v;
}
static inline bool Ge(s32 a, Fx32 b) {
    return a >= b.v;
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

extern "C" void func_0200bee8(Obj *out, s32 unused, Obj *src, Actor *a) {
    Vec3 t;
    func_01ffb98c(&t, a->GetMtx(), &src->pos);
    out->SetPos(t);
    Fx32 ang = Wrap(a->rot.y);
    s32 q    = data_027e1118.v;
    if ((ang.v >= q && Lt(ang.v, Fx32(q) * Fx32(0x3000))) ||
        (Ge(ang.v, Fx32(q) * Fx32(0x5000)) && Lt(ang.v, Fx32(q) * Fx32(0x7000)))) {
        out->dir.x = src->dir.z;
        out->dir.y = src->dir.y;
        out->dir.z = src->dir.x;
    } else {
        out->dir = src->dir;
    }
}
