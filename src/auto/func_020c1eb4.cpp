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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool IsNeg() const {
        return *this < Fx32(0);
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline Fx32 Abs(const Fx32 &a) {
    if (a.IsNeg()) {
        return -a;
    }
    return a;
}

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
    void Copy(const Vec2 &b) {
        x = b.x;
        y = b.y;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    void Set(const Vec2 &b) {
        Copy(b);
    }
    Vec2(const Vec2 &b) {
        Set(b);
    }
    Vec2 operator*(s32 s) const {
        return Vec2(Mul(x.v, s), Mul(y.v, s));
    }
    Vec2 &operator*=(s32 s) {
        *this = *this * s;
        return *this;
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
    u16 w;
    u16 h;
    u8 pad10[4];
    u8 n;
    u8 pad15[0x1c - 0x15];
    Fx32 floors[1];
};

struct Def {
    u8 pad0[0x30];
    s32 kind;
    u8 pad34[0x3c - 0x34];
    Vec2 size;
};

/* Model bounding box, in units of `scale` */
struct Box {
    u8 pad0[0x18];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1e[0x24 - 0x1e];
    s32 scale;
};

struct Model {
    u8 pad0[0x14];
    Box box;
};

struct ModelSet {
    u8 pad0[0xe];
    u16 ofs;
    Model *First() {
        return (Model *) ((u8 *) this + *(s32 *) ((u8 *) this + ofs + 0xc));
    }
};

struct Xform {
    Vec3 pos;
    Rot rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;

    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPosA(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetX(Fx32 a) {
        SetPosA(Vec3(a, pos.y, pos.z));
    }
    void SetY(Fx32 a) {
        SetPosA(Vec3(pos.x, a, pos.z));
    }
    void SetZ(Fx32 a) {
        SetPosA(Vec3(pos.x, pos.y, a));
    }
    void SetRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetRotY(const Fx32 &a) {
        SetRot(Rot(rot.x, a, rot.z));
    }
};

struct Thing {
    u8 pad0[0x78];
    Xform xf;
    u8 paddd[0x130 - 0xe0];
    Def *def;
    u8 pad134[0x1a8 - 0x134];
    ModelSet *model;

    void SetPos(const Vec3 &p) {
        xf.SetPos(p);
    }
    void SetX(Fx32 a) {
        xf.SetX(a);
    }
    void SetY(const Fx32 &a) {
        xf.SetY(a);
    }
    void SetZ(const Fx32 &a) {
        xf.SetZ(a);
    }
    void SetRotY(Fx32 a) {
        xf.SetRotY(a);
    }
};

extern "C" {
extern Fx32 data_027e1114;
void func_01ffbf5c(Vec3 *v, const Fx32 &a);
}

static inline Vec3 Sub(const Fx32 &x, const Fx32 &y, const Fx32 &z, const Vec3 &b) {
    return Vec3((x - b.x).v, (y - b.y).v, (z - b.z).v);
}

/* World coordinate of the edge after cell `i` (cells are 2.0 units wide) */
static inline Fx32 Cell(s32 i, Fx32 org, Fx32 ofs) {
    s32 r = org.v + ((i + 1) << 13);
    r += ofs.v;
    return Fx32(r);
}

static inline Fx32 Cell(s32 i, Fx32 org, Fx32 ofs, Fx32 size) {
    s32 r = org.v + ((i + 1) << 13);
    r += ofs.v;
    r += size.v;
    return Fx32(r);
}

/* Places an object in the house and turns it to face `dir`. Floor objects (kind 0) go on tile (x, z), offset by the
   model's bounding box and the definition's size. The others go on door/wall spot `x`, at cell `z` along it. */
extern "C" void func_020c1eb4(Thing *t, s32 x, s32 z, s32 dir, House *h) {
    Def *def = t->def;
    Box *box = &t->model->First()->box;
    Vec2 ofs;
    s32 scale = box->scale;
    ofs.x.v   = Mul(Abs(Fx32(box->x)).v, scale);
    ofs.y.v   = Mul(Abs(Fx32(box->z)).v, scale);
    if (def->kind == 0) {
        Fx32 *floors = h->floors;
        u8 floor     = ((u8 *) (floors + h->n))[(u32) (z * h->w + x)];
        Vec2 size    = def->size;
        t->SetRotY(data_027e1114 * Fx32(dir << 12));
        if (dir & 1) {
            Fx32 tmp = ofs.x;
            ofs.x    = ofs.y;
            ofs.y    = tmp;
            tmp      = size.x;
            size.x   = size.y;
            size.y   = tmp;
        }
        if (dir >= 2) {
            size *= -0x1000;
        }
        if (size.x < Fx32(0)) {
            size.x = Fx32(0);
        }
        if (size.y < Fx32(0)) {
            size.y = Fx32(0);
        }
        t->SetX(Cell(x, h->x, ofs.x, size.x));
        t->SetZ(Cell(z, h->z, ofs.y, size.y));
        t->SetY(floors[floor]);
    } else {
        Fx32 *floors = h->floors;
        Door *d      = (Door *) (h->off + (s32) (floors + h->n)) + x;
        Fx32 px, py, pz;
        if (d->flags & 1) {
            px = d->pos;
            pz = Cell(z, h->z, ofs.x);
        } else {
            px = Cell(z, h->x, ofs.x);
            pz = d->pos;
        }
        py = floors[d->floor];
        t->SetRotY(data_027e1114 * Fx32(d->flags << 12));
        Vec3 v(0, 0, 0x800);
        func_01ffbf5c(&v, data_027e1114 * Fx32(d->flags << 12));
        t->SetPos(Sub(px, py, pz, v));
    }
}
