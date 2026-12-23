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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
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
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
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

struct Box {
    Fx32 v[6];
};

struct Tri;

struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
    bool Ok() const {
        return dist < Fx32(0x2000);
    }
};

struct Col {
    u8 pad[0x38];
    void *mesh;
};

struct Ent;

struct World {
    u8 pad[0xf8];
    Ent *player;
    Col *col;
};

struct Game {
    u8 pad[0x2160];
    u8 f2158;
};

struct Pad {
    u16 trig;
    u16 held;
};

struct Script {
    u8 pad[0xdf0];
    s32 mode;
};

extern "C" {
extern World *data_0213e0a8;
extern Game *data_0213df5c;
extern Pad *data_0213996c;
extern Script *data_02139a84;
extern Fx32 data_027e1124;
extern Vec3 data_027e1148;
extern Fx32 data_027e1130;
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
void func_020f52a0(Mtx44 *);
void func_020f5680(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Rot *);
Vec3 func_01ffb98c(Mtx44 *, const Vec3 &);
void func_01ffbf5c(Vec3 *v, const Fx32 &a);
Ent *func_02086d00(World *, Ent *, s32, s32, Fx32, s32, s32);
s32 func_0200b8ac(void *);
void func_020d95ec(Box *out, const Vec3 *c, const Vec3 *h);
void func_01ffc54c(void *mesh, Box *b, const Vec3 *dir, Hit *hit);
void func_02085ff0(World *, Ent *);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        func_020f52a0(this);
    }
    void Scale(const Vec3 &s) {
        func_020f5680(this, this, s.x.v, s.y.v, s.z.v);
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
    u8 pad0[0xa];
    u16 id;
    u8 padc[4];
    Vec3 vel;
    void *f1c;
    u8 pad20[4];
    u8 f24[0x78 - 0x24];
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
    void SetPosDirect(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
};

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

static inline void MakeBox(Box *b, const Vec3 &c, const Vec3 &h) {
    func_020d95ec(b, &c, &h);
}

static inline void MoveDirect(Ent *e, const Vec3 &p) {
    e->SetPosDirect(p);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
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

/* Reads the d-pad: up walks forward (3 times faster when `run` is set and the game allows it), down walks backward,
   left and right turn. For actors with `f1c` it first tries a spot 4 units ahead: an entity of type 11 or 2 or a wall
   there blocks walking forward and turning. Returns 1 when the actor moved or turned. */
extern "C" s32 func_02031f74(Ent *o, s32 run) {
    s32 moved   = 0;
    Vec3 pos0   = Id(o->GetPos());
    Rot rot0    = o->GetRot();
    s32 blocked = moved;
    if (o->f1c != NULL) {
        Vec3 fwd(0, 0, 0x4000);
        func_01ffbf5c(&fwd, rot0.y);
        Vec3 pos = Id(o->GetPos());
        MoveDirect(o, pos + fwd);
        Ent *e = func_02086d00(data_0213e0a8, o, 0xb, -1, Fx32(0x19000), -1, 1);
        if (e != NULL && func_0200b8ac(e->f24) != 0) {
            blocked = 1;
        }
        if (blocked == 0) {
            e = func_02086d00(data_0213e0a8, o, 2, -1, Fx32(0x19000), -1, 1);
            if (e != NULL && e->id != 0x37) {
                blocked = 1;
            }
        }
        if (blocked == 0) {
            Vec3 cur = Id(o->GetPos());
            Vec3 dir(0, 0, 0);
            Vec3 c = Id(pos);
            Box box;
            Hit hit;
            c.y.Add(Fx32(0x2000));
            dir = cur - pos;
            MakeBox(&box, c, Vec3(0x1000, 0x1000, 0x1000));
            func_01ffc54c(data_0213e0a8->col->mesh, &box, &dir, &hit);
            if (hit.Ok()) {
                blocked = 1;
            }
        }
        Move(o, pos);
    }
    Fx32 speed(0x6a0);
    if (data_0213df5c->f2158 != 0 && run != 0) {
        speed *= Fx32(0x3000);
    }
    if ((data_0213996c->held & 0x40) && blocked == 0) {
        moved         = 1;
        const Vec3 &p = o->GetPos();
        Mtx44 *m      = o->GetMtx();
        o->vel        = func_01ffb98c(m, Vec3(data_027e1124, data_027e1124, speed)) - p;
    } else if (data_0213996c->held & 0x80) {
        moved         = 1;
        const Vec3 &p = o->GetPos();
        Mtx44 *m      = o->GetMtx();
        o->vel        = func_01ffb98c(m, Vec3(data_027e1124, data_027e1124, -speed)) - p;
    } else {
        o->vel = data_027e1148;
    }
    if ((data_0213996c->held & 0x20) && blocked == 0) {
        moved = 1;
        rot0.y += data_027e1130;
    } else if ((data_0213996c->held & 0x10) && blocked == 0) {
        moved = 1;
        rot0.y -= data_027e1130;
    }
    rot0.y = Wrap(rot0.y);
    Move(o, pos0);
    o->SetRot(rot0);
    if (data_02139a84->mode == 0x32) {
        func_02085ff0(data_0213e0a8, o);
    }
    return moved;
}
