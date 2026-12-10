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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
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
};

struct Obj {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    u16 type;
    u8 padE[0x78 - 0xe];
    Vec3 pos;
};

struct Node {
    Obj *obj;
    Node *next;
};

struct Scene {
    u8 pad[4];
    s32 mode;
};

struct Game {
    u8 pad[0xda8];
    Scene *scene;
};

struct G1 {
    u8 pad[0xfc];
    u32 f;
};

extern "C" {
extern s32 data_027e0000;
extern Game *data_02139fa4;
extern u8 data_027e1ec8;
extern G1 data_027e1e0c;
extern u8 data_027e1148;
extern u8 data_027e1154;
extern s16 data_0212b360[];
extern u8 data_0213d754;
extern Fx32 data_027e112c;
extern u8 data_021178d4;
void func_020f507c(void *);
void func_020eeb98(void *);
void func_020eeb70(void *);
void func_020eebc0(void);
void func_020f0b9c(void);
Node *func_0204561c(void *);
void func_0204b698(u8 *, Vec3 *, Vec3 *);
s32 func_020f6118(s32, s32);
void func_020f835c(s32, s32);
void func_020f8398(s32, s32);
void func_01ffe1e0(s32, void *, s32);
}

static inline s32 GetMode(void) {
    Game *g = data_02139fa4;
    return g->scene ? g->scene->mode : 0x32;
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f6118(y.v, x.v));
}
static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212b360[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b360[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline void Translate(s32 x, s32 y, s32 z) {
    *(volatile s32 *) 0x04000470 = x;
    *(volatile s32 *) 0x04000470 = y;
    *(volatile s32 *) 0x04000470 = z;
}

extern "C" void func_0200fc08(void *arg) {
    Node *n;
    if (data_027e0000 != 0) {
        return;
    }
    if (GetMode() != 2 && GetMode() != 9) {
        return;
    }
    func_020f507c(&data_027e1ec8);
    data_027e1e0c.f &= ~0xa4;
    func_020eeb98(&data_027e1148);
    func_020eeb70(&data_027e1154);
    func_020eebc0();
    func_020f0b9c();
    *(volatile s32 *) 0x04000440 = 3;
    *(volatile s32 *) 0x04000454 = 0;
    *(volatile s32 *) 0x04000440 = 2;
    for (n = func_0204561c(arg); n != 0; n = n->next) {
        Obj *o = n->obj;
        if ((o->flags & 1) == 1 && (o->type == 1 || o->type == 2) && (o->flags & 0x800000) == 0x800000) {
            Vec3 v(0, 0, 0);
            func_0204b698(&data_0213d754, &o->pos, &v);
            Vec3 r(0, 0, 0);
            *(volatile s32 *) 0x04000444 = 0;
            Translate(o->pos.x.v, o->pos.y.v, o->pos.z.v);
            r.x = Atan2(v.z, v.y);
            if (v.x != Fx32(0) || v.y != Fx32(0) || v.z != Fx32(0)) {
                r.x += data_027e112c;
            }
            r.y = Atan2(v.x, v.z);
            if (v.z < Fx32(0)) {
                r.y += data_027e112c;
            }
            func_020f835c(Sin(r.y).v, Cos(r.y).v);
            func_020f8398(Sin(r.x).v, Cos(r.x).v);
            Translate(0, -0x4800, 0);
            *(volatile s32 *) 0x040004c0 = 0;
            *(volatile s32 *) 0x040004c4 = 0;
            *(volatile s32 *) 0x040004a8 = 0;
            *(volatile s32 *) 0x040004a4 = 0x88071;
            *(volatile s32 *) 0x04000500 = 0;
            func_01ffe1e0(3, &data_021178d4, 0x510);
            *(volatile s32 *) 0x04000504 = 0;
            *(volatile s32 *) 0x040004c0 = 0x8000;
            *(volatile s32 *) 0x040004c4 = 0;
            *(volatile s32 *) 0x040004a8 = 0;
            *(volatile s32 *) 0x040004a4 = 0x10880b1;
            *(volatile s32 *) 0x04000500 = 0;
            func_01ffe1e0(3, &data_021178d4, 0x510);
            *(volatile s32 *) 0x04000504 = 0;
            *(volatile s32 *) 0x04000448 = 1;
        }
    }
}
