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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>=(const Fx32 &b) const {
        return v >= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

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
        Copy(b);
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
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 &operator-=(const Vec3 &b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    Vec3 operator*(s32 s) const {
        return Vec3(Mul(x.v, s), Mul(y.v, s), Mul(z.v, s));
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

/* collision body of an actor */
struct Body {
    virtual s32 Hit(Body *o);
    virtual Vec3 Normal(Body *o);
    Vec3 pos;
};

struct Ent {
    u8 pad0[0x10];
    Vec3 vel;
    u8 pad1c[8];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct World;

struct Act {
    u8 pad0[0x28];
    Vec3 target;
    Ent *goal;
    Ent *ent;
    Fx32 radius;
    Fx32 rate;
    u16 anim;
    u8 f46;
    u8 f47;
    u8 f48;
    u8 f49;
    u8 f4a;
    u8 f4b;
    Vec3 next;
    u8 pad58[0x88 - 0x58];
    Vec3 cur;
    Vec3 slide;
    u8 sliding;
    u8 started;
};

extern "C" {
extern World *data_0213e0a8;
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern const Fx32 data_027e1114;
extern Fx32 data_027e1130;
void func_01ffc328(Vec3 *);
void func_01ffbf5c(Vec3 *, const Fx32 &);
Fx32 func_01ffc22c(const Vec3 &);
Fx32 func_01ffc4fc(const Vec3 &, const Vec3 &);
s32 func_020f5c04(s32, s32);
void func_02010f18(Ent *, const Vec3 &, s32);
Ent *func_02086d00(World *, Ent *, s32, s32, Fx32, s32, s32);
Body *func_0200b8ac(void *);
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5c04(y.v, x.v));
}

static inline Fx32 GetAngle(const Vec3 &d) {
    return Atan2(d.x, d.z);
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

/* Steering of the walk-to action: turns the walking direction towards the next path point, and slides along the
   nearest actor when it is in the way. */
extern "C" void func_0201b0c4(Act *o) {
    Ent *ent = o->ent;
    Vec3 d0  = o->next - ent->GetPos();
    Vec3 d   = d0;
    d.y      = Fx32(0);
    func_01ffc328(&d);
    d *= o->rate;
    if (o->started == 0) {
        o->cur.Copy(d);
        o->sliding = 0;
        o->slide   = Vec3(0, 0, 0);
        o->started = 1;
    }
    if (o->cur != d && o->f49 == 0) {
        Vec3 r1 = o->cur;
        Vec3 r2 = o->cur;
        func_01ffbf5c(&r1, data_027e1130);
        func_01ffbf5c(&r2, -data_027e1130);
        const Vec3 &r = func_01ffc22c(Vec3(d0 + r1)) > func_01ffc22c(Vec3(d0 + r2)) ? r1 : r2;
        Vec3 a        = (r - o->cur) * 0x2000 + o->cur - d;
        Vec3 b        = o->cur - d;
        Fx32 ang      = Wrap(GetAngle(a) - GetAngle(b));
        if (ang >= data_027e1114 && ang <= data_027e1114 * Fx32(0x3000)) {
            o->cur.Copy(d);
        } else {
            o->cur.Copy(r);
        }
    }
    d.Copy(o->cur);
    ent->vel.Copy(d);
    func_02010f18(ent, ent->GetPos() + d, 0);
    u8 sliding = o->sliding;
    o->sliding = 0;
    Ent *hit   = func_02086d00(data_0213e0a8, ent, -1, -1, Fx32(0x384000), -1, 1);
    if (hit == 0) {
        return;
    }
    if (o->f49 != 0) {
        return;
    }
    Body *body  = func_0200b8ac(ent->f24);
    Body *other = func_0200b8ac(hit->f24);
    if (body == 0) {
        return;
    }
    if (other == 0) {
        return;
    }
    body->pos += d;
    if (body->Hit(other) == 0) {
        return;
    }
    Vec3 n(0, 0, 0);
    Vec3 dir(0, 0, 0);
    Vec3 e1(0, 0, 0);
    Vec3 e2(0, 0, 0);
    body->pos -= d;
    n   = body->Normal(other);
    n.y = Fx32(0);
    func_01ffc328(&n);
    n *= o->rate;
    e1.Copy(n);
    e2.Copy(n);
    func_01ffbf5c(&e1, data_027e1114);
    func_01ffbf5c(&e2, -data_027e1114);
    if (sliding != 0 && (e1 == o->slide || e2 == o->slide)) {
        dir.Copy(e1 == o->slide ? e1 : e2);
    } else if (sliding != 0) {
        Vec3 s1 = o->slide + e1;
        Vec3 s2 = o->slide + e2;
        if (func_01ffc4fc(o->slide, e1) == Fx32(0)) {
            s1 = d0 + e1;
            s2 = d0 + e2;
        }
        dir.Copy(func_01ffc22c(s1) > func_01ffc22c(s2) ? e1 : e2);
    } else {
        Vec3 t1 = o->cur + e1;
        Vec3 t2 = o->cur + e2;
        dir.Copy(func_01ffc22c(t1) > func_01ffc22c(t2) ? e1 : e2);
    }
    o->sliding = 1;
    o->slide.Copy(dir);
    o->cur.Copy(dir);
    ent->vel.Copy(dir);
    func_02010f18(ent, ent->GetPos() + dir, 0);
}
