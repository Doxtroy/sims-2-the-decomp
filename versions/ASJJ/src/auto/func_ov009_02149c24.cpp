/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
};

struct Spr {
    void *vt;
    u8 pad4[0x50 - 4];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x90 - 0x58];
    void *owner;
};

struct Big {
    void *vt;
    u8 pad4[0xa9 - 4];
    u8 fa9;
    u8 padaa[2];
    s32 fac;
};

struct Sub {
    u8 pad[0x60];
};

struct Scene {
    u8 pad0[0x24];
    Fx32 f24;
    u8 pad28[0x38 - 0x28];
    u8 *f38;
    Sub sub;
    s32 state;
    s32 fa0;
    u8 pada4[0xb4 - 0xa4];
    Fx32 fb4;
    Fx32 fb8;
    Fx32 fbc;
    u8 padc0[4];
    Fx32 fc4;
    Fx32 fc8;
    u8 padcc[4];
    Fx32 fd0;
    u8 padd4[4];
    Big *fd8;
    Spr *fdc;
};

extern "C" {
extern u8 *data_0213df5c;
extern u8 data_ov009_0214bc60[];
extern u8 data_ov009_0214bcf4[];
extern u8 data_ov009_0214bca8[];

void func_ov009_0214b5fc(Sub *);
void func_ov009_0214afb4(Sub *, s32);
void *func_020468a0(s32, s32, s32);
void func_020181b8(void *, s32);
void func_02017760(void *, u16);
void func_02017378(void *, Fx32, Fx32, Fx32, Fx32);
void func_02017224(void *, void *);
void func_02017e60(void *, u8, Fx32, Fx32, Fx32, Fx32);
void func_02017d90(void *, Fx32);
void func_ov009_0214b484(Sub *, void *);
void func_ov009_0214a334(Sub *, Fx32, s32);
void func_ov009_0214aa90(Sub *);
}

static inline Fx32 Lerp(Fx32 x) {
    Fx32 t = (x - Fx32(0x21000)) / Fx32(-0x58000);
    Fx32 u = t * Fx32(-0x2000);
    return u + Fx32(0xc2000);
}

static inline Fx32 Calc(const Fx32 &x) {
    return Lerp(x);
}

extern "C" void func_ov009_02149c24(Scene *o) {
    Big *a;
    Spr *b;
    Spr *c;

    o->fbc   = o->f24;
    o->fb4   = Fx32(0x1000000);
    o->fb8   = Fx32(0x1800000);
    o->state = 1;
    o->fa0   = 0;
    o->fc8   = Fx32(0x4d000);
    o->fc4   = Calc(o->fc8);
    o->fd0   = *(Fx32 *) (data_0213df5c + 0x41e4);
    o->f38   = data_0213df5c + 0x31d0;
    func_ov009_0214b5fc(&o->sub);
    func_ov009_0214afb4(&o->sub, o->state);
    a = (Big *) func_020468a0(0xb0, 0, 4);
    if (a != NULL) {
        func_020181b8(a, 2);
        a->vt  = data_ov009_0214bc60;
        a->fac = -1;
        a->fa9 = 1;
    }
    b = (Spr *) func_020468a0(0x94, 0, 4);
    if (b != NULL) {
        func_02017760(b, 4);
        b->vt    = data_ov009_0214bcf4;
        b->owner = o;
    }
    c = (Spr *) func_020468a0(0x94, 0, 4);
    if (c != NULL) {
        func_02017760(c, 6);
        c->vt    = data_ov009_0214bca8;
        c->owner = o;
    }
    func_02017378(b, Fx32(0), Fx32(0), Fx32(0x30000), Fx32(0x20000));
    b->x = Fx32(0x36000);
    b->y = Fx32(0x88000);
    func_02017224(c, b);
    c->x = Fx32(0x9c000);
    c->y = Fx32(0x88000);
    func_02017378(a, Fx32(-0x9000), Fx32(-0xf000), Fx32(0x1d000), Fx32(0x3000));
    func_02017e60(a, 3, Fx32(0xc2000), Fx32(0x21000), Fx32(0xc4000), Fx32(0x79000));
    func_02017d90(a, Fx32(0x800));
    func_ov009_0214b484(&o->sub, a);
    func_ov009_0214b484(&o->sub, b);
    func_ov009_0214b484(&o->sub, c);
    o->fd8 = a;
    o->fdc = c;
    func_ov009_0214a334(&o->sub, o->fd0, 0);
    func_ov009_0214aa90(&o->sub);
}
