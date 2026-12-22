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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Res {
    u8 pad0[0xe];
    u16 off;
};

struct Obj {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x78 - 8];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 f14c[0x1a8 - 0x14c];
    Res *res;

    void SetPosX(Fx32 v) {
        Vec3 p(v.v, pos.y.v, pos.z.v);
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPosY(Fx32 v) {
        Vec3 p(pos.x.v, v.v, pos.z.v);
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPosZ(Fx32 v) {
        Vec3 p(pos.x.v, pos.y.v, v.v);
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetRotY(Fx32 y) {
        Vec3 r(rot.x, y, rot.z);
        if (r == rot) {
            return;
        }
        rot   = r;
        dirty = 1;
    }
};

struct Global {
    s32 flags;
    u8 pad4[0x10 - 4];
    u8 f10;
    u8 pad11[0x47b4 - 0x11];
    u8 f47ac[4];
};

struct Self {
    u8 pad0[0x44];
    Obj *obj;
    Obj *things[2];
    u8 pad50[0x74 - 0x50];
    u16 sel;
    u16 cur;
};

extern "C" {
void *func_020468a0(s32, s32, s32);
Obj *func_02011b64(void *);
Obj *func_0200fbbc(void *, s32);
void func_020b9558(void *, s32, s32, s32);
void func_020117d0(Obj *, s32);
void func_020f0918(void *, s32, s32);
void func_02011090(Obj *, s32, s32, s32, s32);
void func_ov003_0214ed34(s32, s32, s32, void *);
void func_0200ea74(Obj *, void *);
void func_0200eb18(Obj *);
extern Global *data_0213df5c;

static inline void *ResData(Res *r) {
    return (u8 *) r + *(s32 *) ((u8 *) r + r->off + 0xc);
}

void func_ov003_0214a66c(Self *self) {
    void *p;
    Global *g;

    p = func_020468a0(0x214, 0, 4);
    if (p != NULL) {
        p = func_02011b64(p);
    }
    self->obj = (Obj *) p;
    func_020b9558(self->obj->f14c, 0x987, 0, 0);
    self->obj->flags &= ~4;
    func_020117d0(self->obj, 0);
    func_020f0918(ResData(self->obj->res), 1, 0x40);
    func_020f0918(ResData(self->obj->res), 1, 0x80);
    {
        Fx32 a(-0x1000);
        Obj *o = self->obj;
        o->SetPosX(a);
    }
    {
        Fx32 a(-0x199);
        Obj *o = self->obj;
        o->SetPosY(a);
    }
    {
        Fx32 a(-0x3000);
        Obj *o = self->obj;
        o->SetPosZ(a);
    }
    self->obj->SetRotY(Fx32(-0x114a));
    p = func_020468a0(0x244, 0, 4);
    if (p != NULL) {
        p = func_0200fbbc(p, 0x3a);
    }
    self->things[1] = (Obj *) p;
    func_020117d0(self->things[1], 0);
    func_02011090(self->things[1], 0, 1, 1, 0);
    self->things[1]->flags &= ~1;
    self->things[1]->flags &= ~4;
    p = func_020468a0(0x244, 0, 4);
    if (p != NULL) {
        p = func_0200fbbc(p, 0x39);
    }
    self->things[0] = (Obj *) p;
    func_020117d0(self->things[0], 0);
    func_02011090(self->things[0], 0, 1, 1, 0);
    self->things[0]->flags &= ~1;
    self->things[0]->flags &= ~4;
    if (self->sel != 0) {
        g = data_0213df5c;
        if (g->flags & 1) {
            if (self->sel == 5) {
                func_ov003_0214ed34(self->cur, 5, g->f10, g->f47ac);
            }
            func_0200ea74(self->things[self->cur], data_0213df5c->f47ac);
        }
    } else {
        func_0200eb18(self->things[1]);
        func_0200eb18(self->things[0]);
    }
    self->things[self->cur]->flags |= 1;
}
}
