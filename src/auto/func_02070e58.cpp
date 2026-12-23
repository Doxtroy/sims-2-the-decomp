/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
};

struct Vec2 {
    Fx32 x, y;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

struct Spr {
    void *vt;
    u32 f4;
    u8 pad8[0x14 - 8];
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x90 - 0x58];
    void *f90;
    s32 f94;
    s32 f98;
    u8 f9c;
    u8 f9d;
};

struct Obj;

struct Btn {
    void *vt;
    u8 pad4[0x14 - 4];
    u32 f14;
    u8 pad18[0xac - 0x18];
    Obj *owner;
    Spr *fb0;
    u8 fb4;
};

struct Obj {
    u8 pad0[0x18];
    Spr *f18;
    Spr *f1c;
    Spr *f20;
    Btn *f24;
    Btn *f28;
};

extern "C" {
extern u8 data_0213268c[];
extern u8 data_0211f97c[];
extern u8 *data_0213e434;
extern u8 data_0212fff8[];
extern u8 data_0211f994[];
extern u8 data_0211f9a4[];
extern u8 data_0211f9b4[];
extern Vec2 data_0213e540[];

void func_02051a50(s32, s32, s32);
s32 func_02052258(s32);
s32 func_02051338(s32, s32, s32, s32, s32);
void *func_0204688c(s32, s32, s32);
void func_020181c0(void *, s32);
void func_02015354(Fx32 *, s32);
void func_02017380(void *, Fx32, Fx32, Fx32, Fx32);
void func_02017e68(void *, u8, Fx32, Fx32, Fx32, Fx32);
void func_02016708(void *, void *);
Spr *func_020170c4(void *, s32);
void func_02070be8(void *, u8);
void func_02017d98(void *, Fx32);
void func_02017768(void *, u16);
void func_0201722c(void *, void *);
}

struct Frame {
    Fx32 box0[4];
    Fx32 box2[4];
    Fx32 y0;
    Vec2 p1;
    Vec2 p2;
    Fx32 btn0[8];
    Fx32 btn1[8];
};

static inline Btn *MakeBtn(Obj *o, s32 id, s32 y, Fx32 *t) {
    Btn *b = (Btn *) func_0204688c(0xb8, 0, 4);
    if (b != 0) {
        func_020181c0(b, id);
        b->vt    = data_0213268c;
        b->owner = o;
        b->fb4   = 1;
        func_02015354(&t[3], 0xc);
        func_02015354(&t[2], 0xc);
        func_02015354(&t[1], -0xc);
        func_02015354(&t[0], -0xc);
        func_02017380(b, t[0], t[1], t[2], t[3]);
        func_02015354(&t[7], y);
        func_02015354(&t[6], 0xe8);
        func_02015354(&t[5], y);
        func_02015354(&t[4], 0x3e);
        func_02017e68(b, 0, t[4], t[5], t[6], t[7]);
        b->f14 = (b->f14 & ~0xf000) | 0x5000;
        b->f14 = (b->f14 & ~0xc00) | 0x800;
        func_02016708(b, data_0211f97c);
        Spr *m = (Spr *) func_0204688c(0x74, 0, 4);
        if (m != 0) {
            m = func_020170c4(m, id);
        }
        b->fb0      = m;
        b->fb0->f14 = (b->fb0->f14 & ~0xc00) | 0x400;
        func_02070be8(b, 0);
    }
    return b;
}

static inline Spr *MakeSpr(s32 id, void *anim) {
    Spr *s = (Spr *) func_0204688c(0xa0, 0, 4);
    if (s != 0) {
        func_02017768(s, id);
        s->vt  = data_0212fff8;
        s->f90 = anim;
        s->f94 = 1;
        s->f98 = 0;
        s->f9c = 1;
        s->f9d = 0;
        ((VA *) s)->f9(s->f9d);
    }
    return s;
}

extern "C" void func_02070e58(Obj *o) {
    Frame fr;
    Vec2 *p;
    s32 t;
    s32 n;

    func_02051a50(3, 0, 0);
    n = func_02051338(1, 0x6c, 0xb, func_02052258(0x72f), 1);
    n = func_02051338(n, 0x8c, 0x27, func_02052258(0x40), 1);
    n = func_02051338(n, 0x8c, 0x41, func_02052258(0x3d), 1);
    n = func_02051338(n, 0x80, 0x5c, func_02052258(0x3e), 1);
    func_02051338(n, 0x80, 0x8e, func_02052258(0x3f), 1);

    o->f24 = MakeBtn(o, 0, 0x79, fr.btn0);
    o->f28 = MakeBtn(o, 1, 0xab, fr.btn1);
    func_02017d98(o->f24, *(Fx32 *) (data_0213e434 + 0x2f70));
    func_02017d98(o->f28, *(Fx32 *) (data_0213e434 + 0x2f74));

    o->f18       = MakeSpr(0, data_0211f994);
    o->f18->f14  = (o->f18->f14 & ~0xc00) | 0x400;
    p            = &o->f18->pos;
    p->x.v       = data_0213e540[0].x.v;
    t            = data_0213e540[0].y.v;
    fr.y0.v      = t;
    p->y.v       = t;
    fr.box0[3].v = 0x10000;
    fr.box0[2].v = 0x10000;
    fr.box0[1].v = -0x10000;
    fr.box0[0].v = -0x10000;
    func_02017380(o->f18, fr.box0[0], fr.box0[1], fr.box0[2], fr.box0[3]);

    o->f1c      = MakeSpr(1, data_0211f9a4);
    o->f1c->f14 = (o->f1c->f14 & ~0xc00) | 0x400;
    p           = &o->f1c->pos;
    t           = data_0213e540[1].x.v;
    fr.p1.x.v   = t;
    p->x.v      = t;
    t           = data_0213e540[1].y.v;
    fr.p1.y.v   = t;
    p->y.v      = t;
    func_0201722c(o->f1c, o->f18);

    o->f20       = MakeSpr(2, data_0211f9b4);
    o->f20->f14  = (o->f20->f14 & ~0xc00) | 0x400;
    p            = &o->f20->pos;
    t            = data_0213e540[2].x.v;
    fr.p2.x.v    = t;
    p->x.v       = t;
    t            = data_0213e540[2].y.v;
    fr.p2.y.v    = t;
    p->y.v       = t;
    fr.box2[3].v = 0x12000;
    fr.box2[2].v = 0x12000;
    fr.box2[1].v = 0;
    fr.box2[0].v = 0;
    func_02017380(o->f20, fr.box2[0], fr.box2[1], fr.box2[2], fr.box2[3]);
}
