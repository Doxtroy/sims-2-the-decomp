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
Btn *func_020468a0(s32 a, s32 b, s32 c);
void func_02017760(Btn *p, u16 id);
void func_02017378(Btn *p, Fx32 a, Fx32 b, Fx32 c, Fx32 d);
void func_02017224(Btn *p, Btn *q);
void func_02016700(Btn *p, void *v);
extern u8 data_ov014_0214b108[];
extern u8 data_ov014_0214ae40[];
extern u8 data_ov014_0214ae78[];
extern u8 data_ov014_0214aea8[];
extern u8 data_ov014_0214af00[];
}

static inline void SetPrio(Btn *s, s32 n) {
    s->flags = (s->flags & ~0xF000) | ((n & 15) << 12);
}

extern "C" void func_ov014_0214a0a8(Obj *o) {
    Btn *m;
    s32 w;

    m = func_020468a0(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017760(m, 1);
        m->vt    = data_ov014_0214b108;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->a = m;
    SetPrio(o->a, 1);
    func_02017378(o->a, Fx32(0), Fx32(0), Fx32(0x50000), Fx32(0x38000));
    func_02016700(o->a, data_ov014_0214ae40);
    o->a->pos = Vec2(0x20000, 0x16000);

    m = func_020468a0(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017760(m, 2);
        m->vt    = data_ov014_0214b108;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->b = m;
    SetPrio(o->b, 2);
    func_02017224(o->b, o->a);
    func_02016700(o->b, data_ov014_0214ae78);
    o->b->pos = Vec2(0x88000, 0x16000);

    m = func_020468a0(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017760(m, 3);
        m->vt    = data_ov014_0214b108;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->c = m;
    SetPrio(o->c, 3);
    func_02017224(o->c, o->a);
    func_02016700(o->c, data_ov014_0214aea8);
    o->c->pos = Vec2(0x20000, 0x66000);

    m = func_020468a0(0x94, 0, 4);
    if (m != NULL) {
        w = o->f8;
        func_02017760(m, 4);
        m->vt    = data_ov014_0214b108;
        m->owner = w;
        m->f10   = (m->f10 & ~0xC00) | 0x400;
    }
    o->d = m;
    SetPrio(o->d, 4);
    func_02017224(o->d, o->a);
    func_02016700(o->d, data_ov014_0214af00);
    o->d->pos = Vec2(0x88000, 0x66000);
}
