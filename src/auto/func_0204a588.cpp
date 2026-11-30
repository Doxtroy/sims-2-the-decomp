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
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Sub {
    u8 pad[0xc0];
};

struct Obj {
    Vec3 pos;
    s32 a0, a1, a2, a3;
    Fx32 f1c;
    Fx32 f20;
    u16 ids[2];
    s32 f28;
    Fx32 f2c, f30, f34, f38, f3c, f40;
    s32 f44;
    Sub subs[2];
    s32 f1c8;
    u8 n;
};

extern "C" {
void func_02112044(void *p, s32 n, s32 size, void *ctor, void *dtor);
void func_020b9a24(void *s, s32 id, s32 a, s32 b);
void func_0204aaac(Obj *o);
void func_020b9a54(void);
void func_020b9b84(void);

Obj *func_0204a588(Obj *o, Fx32 a, s32 b, const Vec3 *p, Fx32 c, u16 *ids, u32 n) {
    u8 i;
    o->pos = *p;
    o->a0  = 0;
    o->a1  = 0;
    o->a2  = 0;
    o->a3  = 0;
    o->f1c = a;
    o->f20 = c;
    o->f28 = b;
    func_02112044(o->subs, 2, 0xc0, (void *) func_020b9b84, (void *) func_020b9a54);
    o->n = n;
    for (i = 0; i < n; i++) {
        o->ids[i] = ids[i];
        func_020b9a24(&o->subs[i], o->ids[i], 0, 0);
    }
    o->f20 = Fx32(0x1e000);
    o->f2c = Fx32(0x60);
    o->f30 = Fx32(0x40);
    o->f34 = Fx32(0x10);
    o->f38 = Fx32(0x1000);
    o->f3c = Fx32(0x1000);
    o->f40 = Fx32(0x1000);
    o->f44 = -1;
    func_0204aaac(o);
    return o;
}
}
