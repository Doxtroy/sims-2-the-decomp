/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32, s32);

/* 20.12 fixed point */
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
    Fx32 &operator-=(const Fx32 &b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        Fx32 r(*this);
        r += b;
        return r;
    }
    Fx32 operator-(Fx32 b) const {
        Fx32 r(*this);
        r -= b;
        return r;
    }
    friend Fx32 operator*(Fx32 a, Fx32 b) {
        return Fx32((s32) (((s64) a.v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    Fx32 &operator/=(Fx32 b) {
        *this = Fx32(func_020f59a4(v, b.v));
        return *this;
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    s32 Fix8() const {
        return (v + 8) >> 4;
    }
};

/* Affine parameters of one scanline (BGnPA..BGnY) */
struct Row {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 x;
    s32 y;
};

/* Copy request, run at the next v-blank by func_01ffb234 */
struct Xfer {
    void *src;
    void *dst;
    u16 size;
    u8 x;
    u8 type;
};

struct Cam {
    Fx32 x;
    Fx32 y;
    u8 pad8[0x10 - 0x8];
    Fx32 height;
    u8 pad14[0x18 - 0x14];
    Fx32 zoom;
    s32 fov;
    s32 pitch;
    Fx32 angle;
    void *f28;
    void *f2c;
    u8 active;
};

extern "C" {
extern s16 data_0212ae60[];
extern s32 data_02139a20;
extern Xfer data_02139a24[];
extern Row data_02139d8c[];
extern void *data_027e10fc;
extern void *data_027e1100;
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212ae60[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212ae60[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline void SetMatrix(Row *row, s16 pa, s32 pb, s32 pc, s16 pd) {
    row->pa = pa;
    row->pb = pb;
    row->pc = pc;
    row->pd = pd;
}
static inline void AddXfer(void *src, void *dst, u16 size, u8 x, u8 type) {
    Xfer *e = &data_02139a24[data_02139a20++];
    e->src  = src;
    e->dst  = dst;
    e->size = size;
    e->x    = x;
    e->type = type;
}

/* Computes the affine parameters of the 192 scanlines of the perspective floor */
extern "C" void func_02048484(Cam *o) {
    s32 step = o->fov / 192;
    s32 a;
    Fx32 cos = Cos(o->angle);
    Fx32 sin = Sin(o->angle);
    s32 i;
    Row *row = data_02139d8c;

    for (i = 0, a = 0; i < 0xc0; i++, row++, a += step) {
        s32 ang;
        s32 pitch;
        pitch = o->pitch;
        ang   = pitch + o->fov / 2 - a;
        Fx32 scale;
        scale = o->height / Cos(ang);
        scale *= Cos(ang - pitch);
        scale /= o->zoom;
        s32 p = (cos * scale).Fix8();
        s32 q = (sin * scale).Fix8();
        SetMatrix(row, p, q, -q, p);
        Fx32 h  = Fx32((0x60 - i) << 12);
        Fx32 w  = Fx32(0x80000);
        Fx32 y  = h * scale;
        Fx32 x  = w * scale;
        Fx32 rx = x * cos + y * sin;
        Fx32 ry = y * cos - x * sin;
        row->x  = o->x.Fix8() - rx.Fix8();
        row->y  = o->y.Fix8() - ry.Fix8();
    }
    if (o->active == 0) {
        return;
    }
    void *dstX = data_027e10fc;
    void *dstY = data_027e1100;
    AddXfer(data_02139d8c, dstX, 0xc00, 0x20, 4);
    AddXfer(data_02139d8c, dstY, 0x10, 0x20, 3);
}
