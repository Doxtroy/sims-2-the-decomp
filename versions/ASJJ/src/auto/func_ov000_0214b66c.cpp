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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    s32 Int() const {
        return v >> 12;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct U16One {
    u16 a;
};

struct Spr {
    virtual void f0();
    virtual void Release();
    u8 pad4[4];
    s32 buf[2][0xc0];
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
    u8 pad0[0x118];
    u16 *tbl;
    u8 pad11c[0xc9e0 - 0x11c];
    void *c9e0;
    u8 padc9e4[0xc9f4 - 0xc9e4];
    u8 state;
    u8 padc9f5[2];
    u8 next;
    u8 padc9f8[0xca1c - 0xc9f8];
    Fling fl;
};

extern "C" {
extern U16One data_ov000_0214e494;
void func_0203d0d8(s32);
void func_0203c3d8(s32, s32, s32);
void func_0203d0ac(s32);
void func_0204eed8(s32, s32);
void func_0204ee8c(s32, s32);
void func_02046398(void *, s32, s32);
void func_0203d23c(s32, U16One);
void func_0203c268(s32, s32, s32);
}

static inline s32 ClampX(s32 a) {
    if (a < 0) {
        a = 0;
    } else if (a >= 0x100) {
        a = 0xff;
    }
    return a;
}

extern "C" void func_ov000_0214b66c(Obj *o) {
    o->fl.f30 += o->fl.f34;
    o->fl.f34 += Fx32(0xcc);
    if (o->fl.f3c == 0) {
        o->fl.f3c = 1;
    } else if (o->fl.f3c == 1) {
        o->fl.f3c = 2;
        func_0203d0d8(1);
    }
    if (o->fl.f30 < Fx32(0xc0000)) {
        s32 i;
        Vec2 p;
        Fx32 x, y;
        s32 *buf = o->fl.spr->buf[o->fl.spr->f608 ^ 1];
        p.x = -o->fl.pos.y * o->fl.slope + (o->fl.f30 * o->fl.vel.y) * o->fl.slope + o->fl.pos.x - o->fl.f30 * o->fl.vel.x;
        p.y = -o->fl.pos.y * o->fl.slope - (o->fl.f30 * o->fl.vel.y) * o->fl.slope + o->fl.pos.x + o->fl.f30 * o->fl.vel.x;
        x   = p.x;
        y   = p.y;
        for (i = 0; i < 0xc0; i++) {
            s32 a  = x.Int();
            s32 b  = y.Int();
            a      = ClampX(a);
            b      = ClampX(b);
            u16 v  = o->tbl[i];
            s32 hi = v >> 8;
            s32 x2 = v & 0xff;
            u16 w0;
            s32 x1;
            if ((v & 0xff) > a) {
                x2 = a;
                if (a < hi) {
                    x2 = hi;
                }
            }
            w0 = x2 | (hi << 8);
            x1 = hi;
            if (hi < b) {
                x1 = b;
                if (b > (v & 0xff)) {
                    x1 = v & 0xff;
                }
            }
            buf[i] = w0 | ((u16) ((v & 0xff) | (x1 << 8)) << 16);
            x += o->fl.slope;
            y += o->fl.slope;
        }
        o->fl.spr->f608 ^= 1;
        func_0203c3d8(2, (o->fl.f30 * o->fl.vel.x).v << 4, (o->fl.f30 * o->fl.vel.y).v << 4);
        func_0203c3d8(1, (-(o->fl.f30 * o->fl.vel.x)).v << 4, (-(o->fl.f30 * o->fl.vel.y)).v << 4);
    } else {
        func_0203d0ac(2);
        func_0203d0ac(1);
        if (o->fl.spr != 0) {
            o->fl.spr->Release();
        }
        o->fl.spr = 0;
        func_0204eed8(2, 0x3d);
        func_0204ee8c(0xe, 4);
        func_02046398(o->c9e0, 0, 0x6000);
        func_0203d23c(1, data_ov000_0214e494);
        func_0203c268(1, 0, 0);
        o->state = o->next;
    }
}
