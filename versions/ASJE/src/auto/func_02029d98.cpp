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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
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
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Mtx44;

extern "C" {
void func_0201f0bc(Vec3 *, const Vec3 *);
void func_0202a390(Vec3 *, const Vec3 *);
void func_02015334(Mtx44 *);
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

struct Xform {
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

    Xform(const Vec3 &p, const Vec3 &r, const Vec3 &s) {
        func_0201f0bc(&pos, &p);
        func_0202a390(&rot, &r);
        func_0201f0bc(&scale, &s);
        func_02015334(&mtx);
        dirty = 1;
    }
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

struct Sub {
    s32 f0;
    s32 flags;
};

struct Ent {
    u8 pad0[0xa];
    u16 state;
    u8 pad0c[0x1c - 0xc];
    Sub *f1c;
    u8 pad20[0x78 - 0x20];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;
    u8 paddd[0x128 - 0xdd];
    u8 f128[4];
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetX(const Fx32 &x) {
        SetPosX(x);
    }
    void SetPosX(Fx32 x) {
        SetPos(Vec3(x, pos.y, pos.z));
    }
    void SetZ(const Fx32 &z) {
        SetPosZ(z);
    }
    void SetPosZ(Fx32 z) {
        SetPos(Vec3(pos.x, pos.y, z));
    }
};

struct Grid {
    u8 cell[32][48];
    s32 f600;
    u8 f604;
    u8 f605;
    u8 f606;
};

struct Obj {
    void *vt;
    Ent *ent;
    u8 pad8[0x28 - 0x8];
    s32 idx;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    Grid *grid;
    u8 pad34[0x3c - 0x34];
    Vec3 pos;
    s32 f48;
    Ent *f4c;
};

struct Cam;
extern "C" void func_020bb444(Cam *);

struct Cam {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    u8 pad65[0x264 - 0x65];
    s32 state;
    s32 prev;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetState(s32 s) {
        prev  = state;
        state = s;
        func_020bb444(this);
    }
};

extern "C" {
extern Cam data_02139e74;
extern s32 data_02139e64;
void func_02018af8(void *, s32, Ent *, s32);
void *func_02046814(s32, s32, s32);
Sub *func_02014c30(void *, s32);
void func_02011090(Ent *, s32, s32, s32, s32);
void func_020480b0(s32, s32, s32, s32, s32);
void func_0209e3ac(Grid *);
void func_020bb858(Cam *, const Vec3 *);
void func_02011080(Ent *, Ent *, s32);

s32 func_02029d98(Obj *o, Ent *e) {
    if (o->f2d == 0 && e->state != 0x16) {
        func_02018af8(e->f128, 0x14, o->ent, 2);
        Sub *p = (Sub *) func_02046814(0x214, 3, 4);
        if (p != 0) {
            p = func_02014c30(p, 0x103);
        }
        p->flags &= ~4;
        e->f1c = p;
        func_02011090(e, 0x31, 1, 1, 0);
        o->f4c = e;
        func_020480b0(data_02139e64, 0xb, 0, 0, 0);
        func_0209e3ac(o->grid);
        o->f2c        = 1;
        o->grid->f606 = 1;
        o->pos.Copy(data_02139e74.pos);
        Vec3 look(0, 0xa000, 0);
        Vec3 off = Vec3(-0xa000, 0xa000, -0x14000) + look;
        Ent *t   = o->ent;
        Xform xf(Vec3(0, 0, 0), t->rot, t->scale);
        if (o->ent->state == 0x13) {
            off *= Fx32(0x2000);
        }
        off = func_01ffb98c(xf.GetMtx(), off);
        off = o->ent->pos + off;
        data_02139e74.SetState(4);
        data_02139e74.SetPos(off);
        func_020bb858(&data_02139e74, &(o->ent->pos + look));
        off = o->ent->pos + func_01ffb98c(xf.GetMtx(), Vec3(0, 0, -0x6000));
        o->f4c->SetX(off.x);
        o->f4c->SetZ(off.z);
        func_02011080(o->f4c, o->ent, 0);
    }
    return 0;
}
}
