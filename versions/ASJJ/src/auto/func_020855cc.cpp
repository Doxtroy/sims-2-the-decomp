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

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct GXRgb {
    u16 r : 5;
    u16 g : 5;
    u16 b : 5;
    u16 a : 1;
};

struct GLight {
    Vec3 dir;
    u16 col;
    u16 pad;
};

struct G {
    u8 pad[0x1c0];
    GLight lights[4];
};

struct SLight {
    GXRgb col;
    u16 pad;
    Vec3 dir;
};

struct Set {
    u8 n;
    u8 p1;
    GXRgb amb;
    GXRgb f4;
    u16 p6;
    SLight lights[3];
};

struct Obj {
    u8 p0[8];
    Set sets[2];
};

extern "C" {
extern G *data_0213f4b4;
extern Fx32 data_027e1124;
void func_020ee5ec(u16, u16, s32);
void func_020ee5c8(u16, u16, s32);

void func_020855cc(Obj *o, s32 idx) {
    s32 i;
    G *g;
    Set *s;

    switch (idx) {
        case 0:
        case 1:
            s = &o->sets[idx];
            if (s->n == 0) {
                return;
            }
            for (i = 0; i < o->sets[idx].n; i++) {
                g                = data_0213f4b4;
                g->lights[i].col = *(u16 *) &o->sets[idx].lights[i].col;
                g->lights[i].dir = o->sets[idx].lights[i].dir;
            }
            if (s->n < 4) {
                GXRgb c;
                c.r = 0;
                c.g = 0;
                c.b = 0;
                c.a = 0;
                Vec3 d(data_027e1124.v, data_027e1124.v, 0xe66);
                for (i = s->n; i < 4; i++) {
                    g                = data_0213f4b4;
                    g->lights[i].col = *(u16 *) &c;
                    g->lights[i].dir = d;
                }
            }
            func_020ee5ec(0x7fff, *(u16 *) &o->sets[idx].amb, 0);
            break;
        case 2: {
            GXRgb c;
            c.r = 0;
            c.g = 0;
            c.b = 0;
            c.a = 0;
            Vec3 d(data_027e1124.v, data_027e1124.v, 0xe66);
            for (i = 0; i < 4; i++) {
                g                = data_0213f4b4;
                g->lights[i].col = *(u16 *) &c;
                g->lights[i].dir = d;
            }
            func_020ee5ec(*(u16 *) &c, *(u16 *) &c, 0);
            func_020ee5c8(*(u16 *) &c, *(u16 *) &o->sets[1].f4, 0);
            break;
        }
    }
}
}
