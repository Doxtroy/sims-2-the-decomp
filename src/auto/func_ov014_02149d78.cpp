/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" -pragma "opt_common_subs off" */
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
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
};

struct Spr {
    u8 pad[0x14];
    s32 flags;
    u8 pad2[0x50 - 0x18];
    Vec2 pos;
};

struct Obj {
    u8 pad[0x10];
    Spr *a[5];
    Spr *b[5];
};

static inline void SetPrio(Spr *s, s32 n) {
    s->flags = (s->flags & ~0xF000) | ((n & 15) << 12);
}

extern "C" {
u8 *func_0204688c(s32 a, s32 b, s32 c);
Spr *func_020170c4(u8 *p, u16 i);
void func_02016708(Spr *p, s32 v);
void func_020165bc(Spr *p, u8 v);
extern s32 data_ov014_0214b5b8[];
extern u8 *data_0213e434;

void func_ov014_02149d78(Obj *o) {
    s32 i;
    s32 ya;
    s32 yb;
    Spr *p;
    s32 n;

    i  = 0;
    ya = 0x16;
    yb = 0x24;
    do {
        u8 *m = func_0204688c(0x74, 0, 4);
        if (m != NULL) {
            p = func_020170c4(m, (u16) i);
        } else {
            p = (Spr *) m;
        }
        o->a[i] = p;
        n       = i + 1;
        SetPrio(o->a[i], n);
        o->a[i]->pos = Vec2(0x14000, ya << 12);
        func_02016708(o->a[i], data_ov014_0214b5b8[i]);
        m = func_0204688c(0x74, 0, 4);
        if (m != NULL) {
            p = func_020170c4(m, (u16) i);
        } else {
            p = (Spr *) m;
        }
        o->b[i] = p;
        SetPrio(o->b[i], n);
        o->b[i]->pos = Vec2(0x35000, yb << 12);
        func_02016708(o->b[i], data_ov014_0214b5b8[(u32) (i + 5)]);
        func_020165bc(o->b[i], data_0213e434[i + 0x5b]);
        ya += 32;
        yb += 32;
        i++;
    } while (i < 5);
}
}
