/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef volatile u32 vu32;
typedef volatile u16 vu16;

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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() :
        x(0),
        y(0) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Fx32 LengthSq() const {
        return x * x + y * y;
    }
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 b3 : 1;
    u8 trig : 1;
    u8 b5 : 3;
    u8 pad1[0x29];
    u16 x;
    u16 y;
};

struct Spr {
    void *vtbl;
    u8 pad4[4];
    s32 a[0xc0];
    s32 b[0xc0];
    u8 f608;
};

struct Fling {
    Vec2 pos;
    Vec2 vel;
    Fx32 slope;
    Fx32 f30;
    Fx32 f34;
    Spr *spr;
    u8 f3c;
};

struct Obj {
    u8 pad0[0xc9f4];
    u8 state;
    u8 padc9f5[0xca12 - 0xc9f5];
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    u8 padca1a[2];
    Fling fl;
};

extern "C" {
extern Touch *data_0213d95c;
extern u8 data_021326f4[];
extern u8 data_ov000_0214ec80[];
extern s32 *data_0213e558;
void func_ov000_0214c378(void);
void func_02046384(void *, s32, s32);
void func_020d59bc(s32);
Fx32 func_020ae21c(const Vec2 *);
void func_020ae1e8(Fx32 *, double);
s32 func_02067114(const Fx32 *, Fx32);
void func_02015354(Fx32 *, s32);
Fx32 func_020ae1c0(const Fx32 *, Fx32);
void func_020ae150(Vec2 *, const Fx32 *);
void func_020ae128(Vec2 *);
void *func_0204688c(s32, s32, s32);
void func_020533fc(void *, s32, s32);
void func_02071914(void (*)(void));
}

static inline Fx32 Recip(const Fx32 &a) {
    Fx32 one;
    func_02015354(&one, 1);
    return func_020ae1c0(&one, a);
}

static inline void Normalize(Vec2 *v) {
    Fx32 len = func_020ae21c(v);
    Fx32 eps;
    func_020ae1e8(&eps, 0.0002f);
    if (func_02067114(&len, eps)) {
        Fx32 inv = Recip(len);
        func_020ae150(v, &inv);
    } else {
        func_020ae128(v);
    }
}

static inline void Norm2(Vec2 *v) {
    Normalize(v);
}

static inline void Norm3(Vec2 *v) {
    Norm2(v);
}

static inline void InitSpr(Spr *p) {
    s32 i;
    func_020533fc(p, 0, 0);
    p->vtbl = data_021326f4;
    p->vtbl = data_ov000_0214ec80;
    p->f608 = 0;
    for (i = 0; i < 0xc0; i++) {
        p->b[i] = 0xff00ff;
        p->a[i] = p->b[i];
    }
    *(vu32 *) 0x4001000 |= 0x6000;
    *(vu16 *) 0x4001048 = 0x3b3d;
    *(vu16 *) 0x400104a = 0x39;
    *(vu16 *) 0x4001040 = 0x100;
    *(vu16 *) 0x4001044 = 0xc0;
    *(vu16 *) 0x4001042 = 0x100;
    *(vu16 *) 0x4001046 = 0xc0;
    data_0213e558       = p->a;
    func_02071914(func_ov000_0214c378);
}

extern "C" void func_ov000_0214c000(Obj *o) {
    Touch *t = data_0213d95c;
    Spr *p;

    if (t->trig) {
        o->sx = t->x;
        o->sy = t->y;
        return;
    }
    if (!t->held) {
        return;
    }
    o->cx = t->x;
    o->cy = t->y;
    Vec2 d;
    s32 dx = (o->cx - o->sx) << 12;
    d.x    = Fx32(dx);
    d.y    = Fx32((o->cy - o->sy) << 12);
    if (d.LengthSq() < Fx32(0x100000)) {
        return;
    }
    Vec2 c;
    c.x = Fx32(o->cx << 12);
    c.y = Fx32(o->cy << 12);
    func_02046384(&o->fl, 0, sizeof(Fling));
    func_020d59bc(0x2f);
    o->fl.pos   = c;
    o->fl.slope = Fx32(dx) / d.y;
    o->fl.vel.x = Fx32(0x1999);
    o->fl.vel.y = -o->fl.slope;
    Norm3(&o->fl.vel);
    o->fl.f30 = Fx32(0);
    o->fl.f34 = Fx32(0x2000);
    p         = (Spr *) func_0204688c(0x60c, 3, 4);
    if (p != 0) {
        InitSpr(p);
    }
    o->fl.spr = p;
    o->fl.f3c = 0;
    o->state  = 6;
}
