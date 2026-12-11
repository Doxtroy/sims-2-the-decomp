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
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 a, s32 b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    void Zero() {
        x = y = Fx32(0);
    }
};

struct Elem {
    Vec2 p;
    Vec2 d;
    Fx32 s;
    u8 f;
    Elem() :
        p(0, 0),
        d(0, 0) {}
};

extern "C" {
extern u8 data_02125bac[][2];
s32 func_020ae294(void *o, Elem *e, Elem *out);
}

static inline void ClearD(Elem &e) {
    e.d = Vec2(0, 0);
}
static inline void SetS(Elem &e, Fx32 s) {
    e.s = s;
}

extern "C" s32 func_020ae688(void *o, s32 i, Elem *out) {
    Elem e;
    e.p = Vec2((data_02125bac[i][0] + 8) << 12, (data_02125bac[i][1] + 8) << 12);
    e.d.Zero();
    e.s = Fx32(0x2800);

    e.f = 1;
    if (func_020ae294(o, &e, out)) {
        out->f = 2;
        return 1;
    }
    return 0;
}
