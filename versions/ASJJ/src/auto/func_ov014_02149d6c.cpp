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
u8 *func_020468a0(s32 a, s32 b, s32 c);
Spr *func_020170bc(u8 *p, u16 i);
void func_02016700(Spr *p, void *v);
void func_020165b4(Spr *p, u8 v);
Fx32 func_02083a70(u8 *p);
void func_0203f1ac(u16 id, s32 a, s32 b);
extern u8 *data_0213df5c;
extern u8 data_ov014_0214ade0[];
extern u8 data_ov014_0214ae18[];
extern u8 data_ov014_0214ae48[];
extern s32 data_ov014_0214adc4[];
extern Img *data_ov014_0214b05c[];
extern Img *data_ov014_0214b04c[];

void func_ov014_02149d6c(Obj *o) {
    s32 v;
    u8 *m;
    s32 idx;
    u16 id;

    v = *(s32 *) (data_0213df5c + 0x70);
    m = func_020468a0(0x74, 0, 4);
    if (m != NULL) {
        m = (u8 *) func_020170bc(m, 0);
    }
    o->a = (Spr *) m;
    SetPrio(o->a, 1);
    func_02016700(o->a, data_ov014_0214ade0);
    func_020165b4(o->a, v);
    o->a->pos = Vec2(0x2c000, 0x2a000);
    m         = func_020468a0(0x74, 0, 4);
    if (m != NULL) {
        m = (u8 *) func_020170bc(m, 0);
    }
    o->b = (Spr *) m;
    SetPrio(o->b, 2);
    func_02016700(o->b, data_ov014_0214ae18);
    o->b->pos = Vec2(0x14000, 0x49000);
    if (*(s32 *) (data_0213df5c + 0x74) < 3) {
        func_020165b4(o->b, (func_02083a70(data_0213df5c + 0x18) * Fx32(0x14000)).ToInt());
    } else {
        func_020165b4(o->b, 0x14);
    }
    m = func_020468a0(0x74, 0, 4);
    if (m != NULL) {
        m = (u8 *) func_020170bc(m, 0);
    }
    o->c = (Spr *) m;
    SetPrio(o->c, 3);
    func_02016700(o->c, data_ov014_0214ae48);
    o->c->pos = Vec2(0xad000, 0x45000);
    func_020165b4(o->c, *(s32 *) (data_0213df5c + 0x74));
    idx = data_ov014_0214adc4[*(s32 *) (data_0213df5c + 0x74)];
    id  = data_ov014_0214b05c[idx]->id;
    func_0203f1ac(data_ov014_0214b04c[idx]->id, 0x20, 0x10);
    func_0203f1ac(id, 0x30, 0x10);
}
}
