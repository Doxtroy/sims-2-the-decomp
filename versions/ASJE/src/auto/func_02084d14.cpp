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
    Fx32 operator-() const {
        return Fx32(-v);
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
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
};

struct Shape {
    void *vt;
    Vec3 pos;
    s16 id;
    u8 f12;
    s8 kind;
    u8 f14;
    u8 f15;
    u8 f16;
};

struct Sphere : Shape {
    Fx32 radius;
};

struct Box : Shape {
    Vec3 half;
};

struct RotBox : Box {
    s32 f24;
    Fx32 angle;
};

struct ShapeV {
    virtual s32 Hit(void *);
};

struct ShapeList {
    u8 pad[5];
    u8 count;
};

struct Thing {
    u8 pad0[0x24];
    ShapeList shapes;
};

struct Part {
    u8 alpha;
    u8 f1;
    u8 state;
    u8 pad3[0x11];
};

struct Anim {
    void *f0;
    Part *parts;
    u8 f8;
    u8 count;
    Part *Get(s32 i) {
        return &parts[i];
    }
};

struct Obj {
    void *vt;
    s32 id;
    Thing *things[6];
    Anim *anims[6];
};

struct Ent {
    u8 pad0[0x78];
    Vec3 pos;
};

struct World {
    u8 pad[0xf8];
    Ent *player;
};

struct Cam {
    Vec3 pos;
};

extern "C" {
extern Cam data_02139e74;
extern World *data_0213e440;
void func_0200c558(Sphere *, const Vec3 &, const Fx32 &);
void func_0200c188(Box *);
RotBox *_ZN12ValueManager7GetByIdEl(void *, s32);
void func_01ffbf5c(Vec3 *v, const Fx32 &a);
s32 func_0200d014(const Vec3 &a, const Vec3 &b, const RotBox &box);
}

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

/* Marks the parts whose box is crossed by the camera-player segment (state 2, alpha goes down) and the rest (state 1,
   alpha goes up), then steps the alpha of every part. */
extern "C" void func_02084d14(Obj *o, u16 idx) {
    Sphere s1;
    func_0200c558(&s1, data_02139e74.pos, Fx32(0x5000));
    Sphere s2;
    func_0200c558(&s2, data_0213e440->player->pos, Fx32(0x2000));
    Thing *t = o->things[idx];
    Vec3 a   = Id(data_02139e74.pos);
    Vec3 b   = Id(data_0213e440->player->pos);
    Box box;
    func_0200c188(&box);
    Anim *an = o->anims[idx];
    for (s32 i = 0; i < an->count; i++) {
        an->parts[i].state = 1;
    }
    for (s32 i = 0; i < t->shapes.count; i++) {
        RotBox *r = _ZN12ValueManager7GetByIdEl(&t->shapes, i);
        s32 id    = r->id;
        a         = data_02139e74.pos;
        b         = data_0213e440->player->pos;
        b.y += Fx32(0x8000);
        if (r->kind == 4) {
            a -= r->pos;
            b -= r->pos;
            func_01ffbf5c(&a, -r->angle);
            func_01ffbf5c(&b, -r->angle);
            a += r->pos;
            b += r->pos;
        }
        box.pos  = r->pos;
        box.half = r->half;
        s1.pos   = a;
        s2.pos   = b;
        if (func_0200d014(a, b, *r)) {
            if (o->id == 5 || o->id == 2 || ((ShapeV *) &box)->Hit(&s2) == 0) {
                o->anims[idx]->Get(id - 1)->state = 2;
            } else {
                if (o->anims[idx]->Get(id - 1)->state != 2) {
                    o->anims[idx]->Get(id - 1)->state = 1;
                }
            }
        } else {
            if (o->anims[idx]->Get(id - 1)->state != 2) {
                o->anims[idx]->Get(id - 1)->state = 1;
            }
        }
    }
    Anim *an2 = o->anims[idx];
    for (s32 i = 0; i < an2->count; i++) {
        Part *p = &an2->parts[i];
        switch (p->state) {
            case 0:
                break;
            case 1:
                if (p->alpha < 0x1f) {
                    p->alpha += 3;
                    if (p->alpha > 0x1f) {
                        p->alpha = 0x1f;
                        p->state = 0;
                    }
                } else {
                    p->state = 0;
                }
                break;
            case 2:
                if (p->alpha != 0) {
                    p->alpha -= 3;
                    if ((s8) p->alpha < 0) {
                        p->alpha = 0;
                        p->state = 0;
                    }
                } else {
                    p->state = 0;
                }
                break;
        }
    }
}
