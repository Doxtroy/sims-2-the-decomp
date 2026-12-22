/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

extern "C" s32 func_020f59a4(s32, s32);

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
        return Fx32(func_020f59a4(v, b.v));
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
void *func_020468a0(s32, s32, s32);
Spr *func_020170bc(void *, s32);
void func_02049b14(Spr *, s32);
void func_02016700(Spr *, void *);
void func_0201689c(Spr *, s32);
extern s32 data_027e0000;
extern u8 data_0212f448[];
extern XY data_02138d34[];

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
    p = func_020468a0(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170bc(p, 0);
    }
    o->spr = (Spr *) p;
    func_02049b14(o->spr, 4);
    func_02016700(o->spr, data_0212f448);
    func_0201689c(o->spr, 0);
    o->spr->x.v = data_02138d34[0].x.v;
    o->spr->y   = data_02138d34[0].y + Fx32(0xb9000);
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
