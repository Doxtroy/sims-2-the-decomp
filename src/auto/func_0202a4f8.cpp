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
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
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
};

struct Cam {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    u8 pad65[0x264 - 0x65];
    s32 state;
    s32 prev;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Grid {
    u8 cell[32][48];
    s32 f600;
    u8 f604;
    u8 f605;
    u8 f606;
};

struct Ent {
    u8 pad[0x300];
    u8 f300;
    u8 f301;
};

struct VObj {
    virtual void f0();
    virtual void f1();
};

struct Ctx {
    u8 pad[0x130];
    VObj *f130;
};

struct Obj {
    void *vt;
    Ctx *f4;
    u8 pad8[0x28 - 0x8];
    s32 idx;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    Grid *grid;
    u8 pad34[0x3c - 0x34];
    Vec3 pos;
    s32 f48;
    u8 *f4c;
};

extern "C" {
extern Cam data_02139fb4;
extern Ent data_0213e710[];
extern s32 data_02139fa4;
void func_02029d28(Obj *);
void func_020bb50c(Cam *);
u8 func_0204ca70(s32);
void func_020b38ac(Grid *, Ent *);
void *func_0204688c(s32, s32, s32);
VObj *func_0209410c(void *, Ctx *, s32);
void func_01ffabc8(void *, s32, s32);
void func_02011090(void *, s32, s32, s32, s32);
void func_02048128(s32, s32, s32, s32, s32);

void func_0202a4f8(Obj *o) {
    Ent *e;
    void *p;

    if (o->f2c == 0) {
        return;
    }
    func_02029d28(o);
    if (o->grid->f606 != 0) {
        return;
    }
    data_02139fb4.SetPos(o->pos);
    data_02139fb4.prev = data_02139fb4.state;
    data_02139fb4.state--;
    func_020bb50c(&data_02139fb4);
    o->f2c = 0;
    o->f2d = 1;
    e      = &data_0213e710[o->idx];
    e->f300 |= 1;
    e->f300 |= 2;
    e->f300 = (e->f300 & 7) | (func_0204ca70(4) << 3);
    e->f301 = o->grid->f605;
    func_020b38ac(o->grid, e);
    if (o->f4->f130 != 0) {
        o->f4->f130->f1();
    }
    p = func_0204688c(0x3C, 0, 4);
    if (p != 0) {
        p = func_0209410c(p, o->f4, o->idx);
    }
    o->f4->f130 = (VObj *) p;
    func_01ffabc8(o->f4c + 0xE0, 4, 0);
    func_02011090(o->f4c, 0, 1, 1, 0);
    func_02048128(data_02139fa4, 0xC, 0, 0, 0);
}
}
