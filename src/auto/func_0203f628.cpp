/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Key {
    Fx32 time;
    u8 idx;
    u8 pad[3];
};

struct Tbl {
    u8 count;
    u8 stride;
    u8 pad[2];
    Key k[1];
};

struct Pal {
    Tbl *tbl;
    u16 *dst;
    u16 *src;
    Fx32 t;
    Fx32 speed;
    u8 on;
};

extern "C" {

void func_0203f628(Pal *p, Fx32 t, s32 force) {
    s32 i;
    s32 j;
    u16 *pa;
    u16 *pb;
    Fx32 f;

    if (t == p->t && force == 0) {
        return;
    }
    p->t = t;
    i    = 0;
    while (p->tbl->k[i + 1].time < p->t) {
        i++;
    }
    pa = p->src + p->tbl->stride * p->tbl->k[i].idx;
    pb = p->src + p->tbl->stride * p->tbl->k[i + 1].idx;
    f  = (p->t - p->tbl->k[i].time) / (p->tbl->k[i + 1].time - p->tbl->k[i].time);
    for (j = 0; j < p->tbl->count; j++) {
        s32 db    = ((pb[j] & 0x7c00) >> 10) - ((pa[j] & 0x7c00) >> 10);
        s32 dr    = (pb[j] & 0x1f) - (pa[j] & 0x1f);
        s32 dg    = ((pb[j] & 0x3e0) >> 5) - ((pa[j] & 0x3e0) >> 5);
        s32 b     = ((pa[j] & 0x7c00) >> 10) + (Fx32(db << 12) * f).Int();
        s32 r     = (pa[j] & 0x1f) + (Fx32(dr << 12) * f).Int();
        s32 g     = ((pa[j] & 0x3e0) >> 5) + (Fx32(dg << 12) * f).Int();
        p->dst[j] = ((b << 10) & 0x7c00) | ((r & 0x1f) | ((g << 5) & 0x3e0));
    }
}
}
