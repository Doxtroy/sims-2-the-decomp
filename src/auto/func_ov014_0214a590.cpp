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
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
};

struct Btn {
    void *vt;
    u8 pad4[0x10 - 4];
    s32 f10;
    s32 flags;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x90 - 0x58];
    s32 owner;
};

struct Obj {
    u8 pad[8];
    s32 f8;
    s32 fc;
    Btn *a;
    Btn *b;
    Btn *c;
    Btn *d;
};

extern "C" {
Btn *func_0204688c(s32 a, s32 b, s32 c);
void func_02017768(Btn *p, u16 id);
void func_02017380(Btn *p, Fx32 a, Fx32 b, Fx32 c, Fx32 d);
void func_0201722c(Btn *p, Btn *q);
void func_02016708(Btn *p, void *v);
extern u8 data_ov014_0214b5e8[];
extern u8 data_ov014_0214b328[];
extern u8 data_ov014_0214b360[];
extern u8 data_ov014_0214b390[];
extern u8 data_ov014_0214b3e8[];
}

static inline void SetPrio(Btn *s, s32 n) {
    s->flags = (s->flags & ~0xF000) | ((n & 15) << 12);
}

extern "C" void func_ov014_0214a590(Obj *o) {
    Btn *m;
    s32 w;

    m = func_0204688c(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017768(m, 1);
        m->vt    = data_ov014_0214b5e8;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->a = m;
    SetPrio(o->a, 1);
    func_02017380(o->a, Fx32(0), Fx32(0), Fx32(0x50000), Fx32(0x38000));
    func_02016708(o->a, data_ov014_0214b328);
    o->a->pos = Vec2(0x20000, 0x16000);

    m = func_0204688c(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017768(m, 2);
        m->vt    = data_ov014_0214b5e8;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->b = m;
    SetPrio(o->b, 2);
    func_0201722c(o->b, o->a);
    func_02016708(o->b, data_ov014_0214b360);
    o->b->pos = Vec2(0x88000, 0x16000);

    m = func_0204688c(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017768(m, 3);
        m->vt    = data_ov014_0214b5e8;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->c = m;
    SetPrio(o->c, 3);
    func_0201722c(o->c, o->a);
    func_02016708(o->c, data_ov014_0214b390);
    o->c->pos = Vec2(0x20000, 0x66000);

    m = func_0204688c(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017768(m, 4);
        m->vt    = data_ov014_0214b5e8;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->d = m;
    SetPrio(o->d, 4);
    func_0201722c(o->d, o->a);
    func_02016708(o->d, data_ov014_0214b3e8);
    o->d->pos = Vec2(0x88000, 0x66000);
}
