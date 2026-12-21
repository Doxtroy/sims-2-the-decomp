/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02017D98Fx {
    s32 v;
} Func02017D98Fx;

typedef struct Func02017D98Range {
    Func02017D98Fx min;
    Func02017D98Fx max;
} Func02017D98Range;

typedef struct Func02017D98Obj {
    u8 unk_00[0x50];
    Func02017D98Fx x;
    Func02017D98Fx y;
    u8 unk_58[0x38];
    Func02017D98Fx ratio;
    Func02017D98Range rangeX;
    Func02017D98Range rangeY;
} Func02017D98Obj;

static inline Func02017D98Fx *Func02017D98Make(Func02017D98Fx *r, s32 v) {
    r->v = v;
    return r;
}

static inline const Func02017D98Fx *Func02017D98Min(const Func02017D98Range *r) {
    return &r->min;
}

static inline const Func02017D98Fx *Func02017D98Max(const Func02017D98Range *r) {
    return &r->max;
}

static inline Func02017D98Fx *Func02017D98Sub(Func02017D98Fx *r, const Func02017D98Fx *a, Func02017D98Fx b) {
    r->v = a->v - b.v;
    return r;
}

static inline s32 Func02017D98Mul(const Func02017D98Fx *a, Func02017D98Fx b) {
    return (s32) (((s64) a->v * b.v + 0x800) >> 12);
}

static inline s32 Func02017D98Add(s32 a, Func02017D98Fx b) {
    return a + b.v;
}

static inline s32 Func02017D98Lerp(const Func02017D98Range *r, const Func02017D98Fx *t) {
    Func02017D98Fx diff;

    return Func02017D98Add(Func02017D98Mul(t, *Func02017D98Sub(&diff, Func02017D98Max(r), *Func02017D98Min(r))),
                           *Func02017D98Min(r));
}

static inline void Func02017D98Set(Func02017D98Fx *d, Func02017D98Fx s) {
    d->v = s.v;
}

void func_02017d98(void *arg0, s32 arg1) {
    Func02017D98Obj *o = (Func02017D98Obj *) arg0;
    Func02017D98Fx x;
    Func02017D98Fx kx;
    Func02017D98Fx y;
    Func02017D98Fx ky;

    o->ratio = *(Func02017D98Fx *) &arg1;
    Func02017D98Set(
        &o->x, *Func02017D98Make(&x, Func02017D98Add(Func02017D98Lerp(&o->rangeX, &o->ratio), *Func02017D98Make(&kx, 0x800))));
    Func02017D98Set(
        &o->y, *Func02017D98Make(&y, Func02017D98Add(Func02017D98Lerp(&o->rangeY, &o->ratio), *Func02017D98Make(&ky, 0x800))));
}
