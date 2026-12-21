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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 ToInt() const {
        return (v + 0x800) >> 12;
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
    Spr *a;
    Spr *b;
    Spr *c;
};

struct Img {
    u8 pad[4];
    u16 id;
};

static inline void SetPrio(Spr *s, s32 n) {
    s->flags = (s->flags & ~0xF000) | ((n & 15) << 12);
}

extern "C" {
u8 *func_0204688c(s32 a, s32 b, s32 c);
Spr *func_020170c4(u8 *p, u16 i);
void func_02016708(Spr *p, void *v);
void func_020165bc(Spr *p, u8 v);
Fx32 func_02083ba8(u8 *p);
void func_0203f144(u16 id, s32 a, s32 b);
extern u8 *data_0213e434;
extern u8 data_ov014_0214b2c8[];
extern u8 data_ov014_0214b300[];
extern u8 data_ov014_0214b330[];
extern s32 data_ov014_0214b2ac[];
extern Img *data_ov014_0214b53c[];
extern Img *data_ov014_0214b52c[];

void func_ov014_0214a254(Obj *o) {
    s32 v;
    u8 *m;
    s32 idx;
    u16 id;

    v = *(s32 *) (data_0213e434 + 0x68);
    m = func_0204688c(0x74, 0, 4);
    if (m != NULL) {
        m = (u8 *) func_020170c4(m, 0);
    }
    o->a = (Spr *) m;
    SetPrio(o->a, 1);
    func_02016708(o->a, data_ov014_0214b2c8);
    func_020165bc(o->a, v);
    o->a->pos = Vec2(0x2c000, 0x2a000);
    m         = func_0204688c(0x74, 0, 4);
    if (m != NULL) {
        m = (u8 *) func_020170c4(m, 0);
    }
    o->b = (Spr *) m;
    SetPrio(o->b, 2);
    func_02016708(o->b, data_ov014_0214b300);
    o->b->pos = Vec2(0x14000, 0x49000);
    if (*(s32 *) (data_0213e434 + 0x6c) < 3) {
        func_020165bc(o->b, (func_02083ba8(data_0213e434 + 0x18) * Fx32(0x14000)).ToInt());
    } else {
        func_020165bc(o->b, 0x14);
    }
    m = func_0204688c(0x74, 0, 4);
    if (m != NULL) {
        m = (u8 *) func_020170c4(m, 0);
    }
    o->c = (Spr *) m;
    SetPrio(o->c, 3);
    func_02016708(o->c, data_ov014_0214b330);
    o->c->pos = Vec2(0xad000, 0x45000);
    func_020165bc(o->c, *(s32 *) (data_0213e434 + 0x6c));
    idx = data_ov014_0214b2ac[*(s32 *) (data_0213e434 + 0x6c)];
    id  = data_ov014_0214b53c[idx]->id;
    func_0203f144(data_ov014_0214b52c[idx]->id, 0x20, 0x10);
    func_0203f144(id, 0x30, 0x10);
}
}
