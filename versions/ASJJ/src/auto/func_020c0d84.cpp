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
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3((x - b.x).v, (y - b.y).v, (z - b.z).v);
    }
    Fx32 Pitch() const {
        return Atan2(y, Sqrt(x * x + z * z));
    }
    Fx32 Yaw() const {
        return Atan2(x, z);
    }
};

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    void Zero() {
        x = Fx32(0);
        y = Fx32(0);
        z = Fx32(0);
    }
    Rot(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
};

struct Door {
    Fx32 pos;
    u8 flags;
    u8 floor;
    u8 lo;
    u8 hi;
};

struct House {
    s32 off;
    Fx32 x;
    Fx32 z;
    u8 padc[0x14 - 0xc];
    u8 n;
    u8 pad15[0x1c - 0x15];
    Fx32 floors[1];

    Door *GetDoor(s32 i) {
        s32 at;
        s32 k;
        at = n;
        k  = off;
        at = (s32) &floors[at];
        k += at;
        return (Door *) k + i;
    }
};

struct CamMove {
    u8 pad0[0x5c];
    s32 state;
    u8 pad60[0x70 - 0x60];
    s32 pos0[3];
    s32 dpos[3];
    s32 rot0[3];
    s32 drot[3];
    u8 pada0[0x140 - 0xa0];
    House *house;
};

extern "C" {
extern u8 data_02139a94;
s32 *func_020c1130(void *);
s32 *func_020c1128(void *);
void func_02085e88(void *, const void *);
void func_020c10f8(void *, const void *);
void func_020b2814(void *, const void *, const void *);
void func_020c10a8(void *, const void *, const void *);
}

static inline void Start(CamMove *o, const Vec3 &pos, const Rot &rot) {
    Vec3 at;
    Rot to;
    to.x = rot.x;
    to.y = rot.y;
    to.z = rot.z;
    at   = pos;
    s32 d[3];
    s32 r[3];
    func_02085e88(o->pos0, func_020c1130(&data_02139a94));
    func_020b2814(d, &at, o->pos0);
    func_02085e88(o->dpos, d);
    func_020c10f8(o->rot0, func_020c1128(&data_02139a94));
    func_020c10a8(r, &to, o->rot0);
    func_020c10f8(o->drot, r);
    o->state = 2;
}

extern "C" void func_020c0d84(CamMove *o, Actor *a, s32 idx) {
    House *h = o->house;
    Door *d  = h->GetDoor(idx);
    Vec3 p(0, 0, 0);
    Vec3 dir(0, 0, 0);
    Rot rot;
    Fx32 mid;
    rot.Zero();
    p.y = h->floors[d->floor] + Fx32(0x1e000);
    mid = Fx32((d->lo + ((d->hi - d->lo) >> 1)) << 13);
    if (d->flags & 1) {
        p.x = d->pos + Fx32((d->flags & 1) * ((d->flags & 2) - 1) * 0x28 << 12);
        p.z = mid + h->z;
    } else {
        p.x = mid + h->x;
        p.z = d->pos + Fx32((1 - (d->flags & 1)) * ((d->flags & 2) - 1) * 0x28 << 12);
    }
    dir   = p - Vec3(a->pos.x.v, (a->pos.y + Fx32(0xa000)).v, a->pos.z.v);
    rot.z = Fx32(0);
    rot.x = -dir.Pitch();
    rot.y = dir.Yaw();
    Start(o, p, rot);
}
