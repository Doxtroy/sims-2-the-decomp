/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

extern "C" s32 func_020f5eb8(s32, s32);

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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
};

struct XY {
    Fx32 x;
    Fx32 y;
};

struct Spr {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
    u8 pad68[4];
    Fx32 vz;
};

struct O {
    u8 pad[0x2e8];
    s32 f2e8;
    u16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x2f1 - 0x2ef];
    u8 f2f1;
    u8 pad2f2[0x34c - 0x2f2];
    Spr *spr;
};

extern "C" {
void *func_0204688c(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049b00(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
extern s32 data_027e0000;
extern u8 data_0212f948[];
extern XY data_02139254[];

void func_020074e4(O *o) {
    void *p;

    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    if (o->spr != NULL) {
        if (o->spr != NULL) {
            ((V *) o->spr)->f1();
        }
    }
    p = func_0204688c(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->spr = (Spr *) p;
    func_02049b00(o->spr, 4);
    func_02016708(o->spr, data_0212f948);
    func_020168a4(o->spr, 0);
    o->spr->x.v = data_02139254[0].x.v;
    o->spr->y   = data_02139254[0].y + Fx32(0xb9000);
    Fx32 a(0x5000);
    Fx32 b(0x70000);
    if (o->f2f1 == 0) {
        a = Fx32(0x5000);
        b = Fx32(0xf0000);
    }
    o->spr->vy = -(o->spr->y - a) / Fx32(0xc000);
    o->spr->vz = Fx32(0);
    o->spr->vx = -(o->spr->x - b) / Fx32(0xc000);
    o->f2e8    = -1;
    o->f2ee    = 0;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}
}
