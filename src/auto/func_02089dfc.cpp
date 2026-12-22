/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32 num, s32 den);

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
    Fx32 operator*(s32 b) const {
        return Fx32(b * v);
    }
};

/* One keyframe of an environment track (0xc bytes). 0x8000 in fog/color means "not set". */
struct Key {
    Fx32 x;
    u16 fog;
    u16 color; /* RGB555 */
    u8 alpha;
    u8 pad9[3];
    const Fx32 &X() const {
        return x;
    }
};

struct Track {
    u8 pad0[4];
    Key *keys;
    u16 id;
    u8 count;
};

static inline s32 Raw(const Fx32 &a) {
    return a.v;
}

static inline s32 MulInt(s32 d, Fx32 t) {
    return (s32) (((s64) d * t.v + 0x800) >> 12);
}

extern "C" {
extern Fx32 data_027e110c;

/* Samples a looping keyframe track at t (one lap = data_027e110c) and interpolates every channel. */
void func_02089dfc(void *self, Track *e, Fx32 t, Fx32 *x, Fx32 *alpha, Fx32 *r, Fx32 *g, Fx32 *b, u16 *fog) {
    u32 j;
    u32 n = e->count;
    s32 w = data_027e110c.v;
    u32 i = (s32) (n * t.v) / w;
    j     = i + 1;
    if (j >= n) {
        j -= n;
    }
    Fx32 f  = Fx32(func_020f5eb8((t * Fx32(n << 12) - Fx32(i * w)).v, w));
    Key *k0 = &e->keys[i];
    Key *k1 = &e->keys[j];

    *alpha = f * (k1->alpha - k0->alpha) + Fx32(k0->alpha << 12);
    *x     = (k1->x - k0->X()) * f + k0->X();
    if (k0->color == 0x8000) {
        if (k1->color == 0x8000) {
            *r = *g = *b = Fx32(0x8000000);
        } else {
            *r = Fx32((k1->color & 0x1f) << 12);
            *g = Fx32(((k1->color & 0x3e0) >> 5) << 12);
            *b = Fx32(((k1->color & 0x7c00) >> 10) << 12);
        }
    } else if (k1->color == 0x8000) {
        *r = Fx32((k0->color & 0x1f) << 12);
        *g = Fx32(((k0->color & 0x3e0) >> 5) << 12);
        *b = Fx32(((k0->color & 0x7c00) >> 10) << 12);
    } else {
        *r = Fx32(((k1->color & 0x1f) - (k0->color & 0x1f)) * Raw(f)) + Fx32((k0->color & 0x1f) << 12);
        *g = Fx32((((k1->color & 0x3e0) >> 5) - ((k0->color & 0x3e0) >> 5)) * Raw(f)) + Fx32(((k0->color & 0x3e0) >> 5) << 12);
        *b = Fx32((((k1->color & 0x7c00) >> 10) - ((k0->color & 0x7c00) >> 10)) * Raw(f)) +
             Fx32(((k0->color & 0x7c00) >> 10) << 12);
    }
    u16 f0 = k0->fog;
    if (f0 == 0x8000) {
        *fog = k1->fog;
        return;
    }
    u16 f1 = k1->fog;
    if (f1 == 0x8000) {
        *fog = f0;
        return;
    }
    *fog = f0 + MulInt(f1 - f0, f);
}
}
