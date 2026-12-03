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

struct V3 {
    s32 x, y, z;
};

struct Obj {
    V3 a;
    V3 b;
    V3 c;
    u8 d[0x40];
    u8 f64;
    u8 pad65[3];
    s32 f68;
    s32 pad6c;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7c;
    s32 f80;
    s32 f84;
    u8 f88[0x238 - 0x88];
    s32 f238, f23c, f240, f244, f248, f24c, f250, f254, f258, f25c, f260;
    s32 f264;
    s32 f268;
    s32 f26c, f270, f274, f278, f27c, f280, f284;
    s32 f288, f28c, f290;
    s32 pad294;
    s32 f298, f29c, f2a0;
    s32 pad2a4[3];
    s32 f2b0, f2b4;
    u8 f2b8, f2b9, f2ba, f2bb;
    s32 pad2bc;
    s32 f2c0;
};

extern "C" {
extern V3 data_027e113c;
extern V3 data_027e1154;
void func_0201f134(void *, void *);
void func_0202a408(void *, void *);
void func_02015334(void *);
void func_020be1f8(void *);
s64 func_0210f908(s64, s64);

Obj *func_020bbb74(Obj *o) {
    V3 t;
    Fx32 a;
    s32 k;
    t.x = 0;
    t.y = 0;
    t.z = 0x64000;
    func_0201f134(&o->a, &t);
    func_0202a408(&o->b, &data_027e113c);
    func_0201f134(&o->c, &data_027e1154);
    func_02015334(o->d);
    k      = 0x3243;
    o->f64 = 1;
    o->f68 = 0;
    a      = Fx32(0x2d000);
    o->f70 = func_0210f908((s64) a.v * k, 0xb4000);
    o->f74 = 0x800;
    o->f78 = 0x5dc000;
    o->f7c = 0;
    o->f80 = 0;
    o->f84 = 0;
    func_020be1f8(o->f88);
    o->f238 = 0;
    o->f23c = 0;
    o->f240 = 0;
    o->f244 = 0;
    o->f248 = 0;
    o->f24c = 0;
    o->f250 = 0;
    o->f254 = 0;
    o->f258 = 0;
    o->f25c = 0;
    o->f260 = 0;
    o->f268 = o->f264 = 3;
    o->f26c           = 0x2a000;
    o->f270           = 0x9000;
    o->f274           = 0x10000;
    o->f278           = 0x1e000;
    o->f27c           = 0x46000;
    o->f280           = 0x1000;
    o->f284           = 0x5000;
    o->f288           = 0;
    o->f28c           = 0;
    o->f290           = 0;
    o->f298           = 0;
    o->f29c           = 0;
    o->f2a0           = 0;
    o->f2b0           = 0;
    o->f2b4           = 0;
    o->f2b8           = 0;
    o->f2b9           = 0;
    o->f2ba           = 0;
    o->f2bb           = 0;
    o->f2c0           = -1;
    return o;
}
}
