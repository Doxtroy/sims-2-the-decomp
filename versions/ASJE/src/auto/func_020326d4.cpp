/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5d7c(s32, s32);
extern "C" s32 func_020f5fdc(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(const Fx32 &b) {
        v -= b.v;
        return *this;
    }
    void Add(Fx32 b) {
        v += b.v;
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
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    Fx32 &operator/=(Fx32 b) {
        *this = *this / b;
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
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
        x.v += b.x.v;
        y.Add(b.y);
        z.Add(b.z);
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Rot(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    void Copy(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Rot &operator=(const Rot &b) {
        Copy(b);
        return *this;
    }
    bool operator==(const Rot &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    bool operator!=(const Rot &b) const {
        return !(*this == b);
    }
};

struct Mtx44;

struct Game {
    u8 pad[0x2158];
    u8 f2158;
};

struct Pad {
    u16 trig;
    u16 held;
};

struct Cam {
    u8 pad[0x10];
    Fx32 yaw;
};

extern "C" {
extern Game *data_0213e2f4;
extern Pad *data_02139d4c;
extern Cam data_02139e74;
extern Fx32 data_027e1124;
extern Vec3 data_027e1148;
extern Fx32 data_027e111c;
extern Fx32 data_027e1114;
void func_020f5678(Mtx44 *);
void func_020f5a58(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Rot *);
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
    void Rotate(Rot *r) {
        func_01ffba84(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    u8 pad0[0x10];
    Vec3 vel;
    u8 pad1c[0x78 - 0x1c];
    Vec3 pos;
    Rot rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

    const Vec3 &GetPos() const {
        return pos;
    }
    const Rot &GetRot() const {
        return rot;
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
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void ApplyRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetRot(const Rot &r) {
        ApplyRot(r);
    }
    void ApplyRotY(const Fx32 &ry) {
        ApplyRot(Rot(rot.x, ry, rot.z));
    }
    void SetRotY(const Fx32 &ry) {
        ApplyRotY(ry);
    }
    void SetAngle(Fx32 ry) {
        ApplyRotY(ry);
    }
};

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5fdc(y.v, x.v));
}

static inline Fx32 GetAngle(const Vec3 &d) {
    return Atan2(d.x, d.z);
}

/* Sets the actor's velocity from the d-pad, relative to the camera yaw: up and down give the first component, left and
   right add the second one. `run` triples the speed when the game allows it, `slow` divides it by 3. The actor then
   faces the direction it is about to move in; without input the velocity is zero. */
extern "C" void func_020326d4(Ent *o, s32 run, s32 slow) {
    Vec3 pos0  = Id(o->GetPos());
    Vec3 start = Id(o->GetPos());
    Fx32 speed(0x6a0);
    if (data_0213e2f4->f2158 != 0 && run != 0) {
        speed *= Fx32(0x3000);
    }
    if (slow != 0) {
        speed /= Fx32(0x3000);
    }
    o->vel    = data_027e1148;
    s32 moved = 0;
    if (data_02139d4c->held & 0x40) {
        moved = 1;
        o->SetRotY(data_02139e74.yaw);
        Rot r = o->GetRot();
        r.y -= data_027e111c;
        o->SetRot(r);
        const Vec3 &p = o->GetPos();
        Mtx44 *m      = o->GetMtx();
        o->vel += func_01ffb98c(m, Vec3(data_027e1124, data_027e1124, speed)) - p;
    } else if (data_02139d4c->held & 0x80) {
        moved = 1;
        o->SetRotY(data_02139e74.yaw);
        const Vec3 &p = o->GetPos();
        Mtx44 *m      = o->GetMtx();
        o->vel += func_01ffb98c(m, Vec3(data_027e1124, data_027e1124, speed)) - p;
    }
    if (data_02139d4c->held & 0x20) {
        moved = 1;
        o->SetRotY(data_02139e74.yaw);
        Rot r = o->GetRot();
        r.y -= data_027e1114;
        o->SetRot(r);
        const Vec3 &p = o->GetPos();
        Mtx44 *m      = o->GetMtx();
        o->vel += func_01ffb98c(m, Vec3(data_027e1124, data_027e1124, speed)) - p;
    } else if (data_02139d4c->held & 0x10) {
        moved = 1;
        o->SetRotY(data_02139e74.yaw);
        Rot r = o->GetRot();
        r.y += data_027e1114;
        o->SetRot(r);
        const Vec3 &p = o->GetPos();
        Mtx44 *m      = o->GetMtx();
        o->vel += func_01ffb98c(m, Vec3(data_027e1124, data_027e1124, speed)) - p;
    }
    if (moved == 0) {
        o->vel = data_027e1148;
    }
    Vec3 next = o->vel + o->GetPos();
    if (start != next) {
        Vec3 d = next - start;
        o->SetAngle(GetAngle(d));
    }
    Move(o, pos0);
}
