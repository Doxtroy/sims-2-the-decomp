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
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct Info {
    u8 p0[4];
    u16 count;
};

struct Anim {
    Fx32 pos;
    s32 f4;
    Info *info;
    Fx32 Len() const {
        return Fx32(info->count << 12);
    }
};

struct S8 {
    Anim *a;
    u16 b;
};

extern "C" {
extern s32 data_027e1124;

bool func_020b8da8(S8 *e, Fx32 d, s32 wrap) {
    Anim *a = e->a;
    bool r  = false;
    Fx32 t(a->pos.v + d.v);
    if (t >= a->Len()) {
        if (wrap) {
            t.v = data_027e1124;
        } else {
            t = a->Len();
        }
        r = true;
    } else if (t.v < data_027e1124) {
        if (wrap) {
            t += a->Len();
        } else {
            t.v = data_027e1124;
        }
        r = true;
    }
    a->pos = t;
    return r;
}
}
