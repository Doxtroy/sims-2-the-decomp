/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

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
    Vec2(s32 ax, s32 ay) {
        y.v = ay;
        x.v = ax;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x10 - 8];
    u32 f10;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Msg {
    u8 pad[0x10];
    void *f10;
    u8 pad14[4];
};

struct G {
    u8 pad[0xf8];
    void *f8;
};

struct Obj {
    u8 pad[0x24];
    u8 f24;
    u8 f25;
    u8 pad26[2];
    void *f28;
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    void *f30;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 pad37;
    Spr *s38;
    Spr *s3c;
    Spr *s40;
    Spr *s44;
    Spr *s48;
    u8 f4c;
    u8 f4d;
    u8 f4e;
    u8 pad4f[3];
    u8 f52;
    u8 pad53;
    u16 f54;
    u16 f56;
    u8 f58;
    u8 pad59;
    u16 f5a;
    u8 f5c;
    u8 f5d;
    u8 f5e;
    u8 f5f;
    u8 f60;
};

extern "C" {
extern s32 data_027e0000;
extern C16 data_02134e78;
extern C16 data_02124c74[];
extern C16 data_02124c68[];
extern u8 data_02124c70[];
extern u8 data_02124c6c[];
extern u8 data_02134e7c[];
extern u16 data_02124c50;
extern u8 data_02134e9c[];
extern u8 data_02134e8c[];
extern u8 data_02134e84[];
extern u8 data_02134e94[];
extern G *data_0213e580;

void func_0203cfb0(s32);
void func_0203c540(void);
void func_0203cec4(s32);
void func_0203d208(s32, C16);
void func_0203cc08(s32, s32);
void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
Spr *func_0204688c(s32, s32, s32);
Spr *func_020170c4(Spr *, s32);
void func_02049b00(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
void func_02016688(Spr *, u16, s32);
void func_020364c0(Msg *);
void func_020117e8(void *, s32, Msg *, s32);
void func_02018acc(Msg *);

static inline void Show(s32 bg, s32 id, s32 fl) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e23c(bg, id, 1, 0, 0, 0x100, p, q, fl);
}

static inline void ShowZ(s32 bg, s32 id, s32 fl) {
    Show(bg, id, fl);
}

static inline void Show2(s32 bg, s32 id, U16Pair &p, s32 x, s32 y, s32 fl) {
    U8Quad q;
    u8 *pb;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    p.a   = x;
    p.b   = y;
    func_0203e23c(bg, id, 1, 0, 0, 0x100, p, q, fl);
}

static inline void ShowXY(s32 bg, s32 id, s32 x, s32 y, s32 fl) {
    U16Pair p;
    Show2(bg, id, p, x, y, fl);
}

static inline void MakeA(Spr **pp, Vec2 pos) {
    Spr *s = func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    *pp = s;
    func_02049b00(*pp, 1);
    (*pp)->f10 |= 0x2000;
    func_02016708(*pp, data_02134e7c);
    (*pp)->x.v = pos.x.v;
    (*pp)->y.v = pos.y.v;
    func_020168a4(*pp, 1);
    func_02016688(*pp, data_02124c50, 0);
    (*pp)->f4 |= 0x10;
}

static inline void Make(Spr **pp, s32 pal, void *anim, Fx32 px, Fx32 py, s32 prio) {
    Spr *s = func_0204688c(0x74, 0, 4);
    if (s != 0) {
        s = func_020170c4(s, 0);
    }
    *pp = s;
    func_02049b00(*pp, pal);
    func_02016708(*pp, anim);
    (*pp)->x.v = px.v;
    (*pp)->y.v = py.v;
    func_020168a4(*pp, prio);
}

static inline void Toggle(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

void func_020a06d0(Obj *o) {
    C16 c = data_02134e78;
    void *g;

    func_0203cfb0(0);
    func_0203c540();
    func_0203cec4(0x1000);
    func_0203d208(3, c);
    func_0203cc08(3, 0);
    ShowZ(3, 0xf64, 0);
    func_0203d208(2, data_02124c74[1]);
    func_0203cc08(2, 0);
    func_0203d208(2, data_02124c74[0]);
    func_0203cc08(2, 0);
    ShowXY(2, 0xf83, 8, 0, 1);
    func_0203d208(1, data_02124c68[1]);
    func_0203cc08(1, 0);
    func_0203d208(1, data_02124c68[0]);
    func_0203cc08(1, 0);
    ShowXY(1, 0xf6b, 8, 14, 1);
    o->f24 = 0;
    o->f25 = 0;
    o->f28 = data_02124c70;
    o->f2c = 0;
    o->f2d = 0;
    o->f2e = 0;
    o->f2f = 0;
    o->f30 = data_02124c6c;
    o->f34 = 0;
    o->f35 = 0;
    MakeA(&o->s38, Vec2(0x80000, 0x60000));
    o->f36 = 0;
    Make(&o->s3c, 0, data_02134e9c, Fx32(0xd0000), Fx32(0x10000), 0);
    Make(&o->s40, 1, data_02134e8c, Fx32(0xd0000), Fx32(0x10000), 0);
    o->s40->f4 &= ~1;
    Make(&o->s44, 0, data_02134e84, Fx32(0x10000), Fx32(0x10000), 0);
    Make(&o->s48, 1, data_02134e94, Fx32(0x10000), Fx32(0x10000), 0);
    o->s48->f4 &= ~1;
    o->f4c = 0;
    o->f4d = 0;
    o->f4e = 0;
    o->f54 = 0;
    o->f56 = 0;
    o->f52 = 0;
    o->f58 = 0;
    o->f5a = 0;
    o->f5e = 0;
    o->f5d = 0;
    o->f5c = 0;
    o->f5f = 0;
    o->f60 = 0;
    Toggle();
    g = data_0213e580->f8;
    if (g != 0) {
        Msg m;
        func_020364c0(&m);
        m.f10 = &o->f58;
        func_020117e8(g, 0x32, &m, 0);
        func_02018acc(&m);
    }
    Toggle();
}
}
