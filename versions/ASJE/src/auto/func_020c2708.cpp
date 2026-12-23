/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5d7c(s32, s32);
extern s16 data_0212b220[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5d7c(v, b.v));
    }
    Fx32 operator>>(s32 n) const {
        return Fx32(v >> n);
    }
};

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b220[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline u16 PackRgb555(const Fx32 &r, const Fx32 &g, const Fx32 &b) {
    return (r.v >> 12) | ((g.v >> 12) << 5) | ((b.v >> 12) << 10);
}

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2(const Vec2 &b) {
        *this = b;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        return Vec2(x + b.x, y + b.y);
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &a, const Fx32 &b, const Fx32 &c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
};

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
};

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    u16 type;
    u8 pade[0x210 - 0xe];
    u8 alpha;

    void SetAlpha(const Fx32 &a) {
        alpha = a.v >> 12;
    }
    void SetVisible(bool on) {
        if (on) {
            flags |= 1;
        } else {
            flags &= ~1;
        }
    }
};

struct Node {
    Actor *obj;
    Node *next;
};

struct List {
    u8 pad[0x34];
};

struct World {
    u8 pad0[0xf8];
    Actor *player;
};

struct Btn {
    u8 pad0[0x8c];
    u8 hit;

    bool Take() {
        u8 r = hit;
        hit  = 0;
        return r;
    }
};

struct Bg {
    u8 pad0[0x80];
    Vec2 scroll;
    s32 f88;
    s32 f8c;

    void SetScroll(Fx32 x, Fx32 y) {
        f8c    = 0;
        scroll = Vec2(x, y);
    }
};

struct Cam;
struct Item;

struct Entry {
    u8 pad[0x54];
    s32 cnt;
};

struct Inv {
    Entry e[8];
    u8 pad2c0[0x2e0 - 0x2c0];
    s32 cur;

    u8 Count() {
        return e[cur].cnt;
    }
};

struct Save {
    u8 pad[0x41f8];
    Inv inv;
};

struct Obj {
    u8 pad0[0x48];
    Vec2 pos;
    Vec2 prev;
    u8 f58;
    u8 f59;
    u8 f5a;
    u8 f5b;
    s32 state;
    s32 f60;
    s32 f64;
    Fx32 f68;
    s32 mode;
    s32 pos0[3];
    s32 dpos[3];
    s32 rot0[3];
    s32 drot[3];
    Fx32 angle;
    u8 pada4[0xcc - 0xa4];
    Item *a[6];
    Item *b[14];
    u8 pad11c[0x124 - 0x11c];
    Actor *f124;
    u8 pad128[0x12c - 0x128];
    Btn *f12c;
    void *f130;
    u8 pad134[0x13c - 0x134];
    Bg *bg;

    void SetBg(Vec2 p) {
        bg->SetScroll(p.x - Fx32(0x28000), p.y - Fx32(0x18000));
    }
};

extern "C" {
void func_020bb444(Cam *);
}

struct Cam {
    u8 pad0[0x264];
    s32 state;
    s32 prev;

    void SetState(s32 s) {
        prev  = state;
        state = s;
        func_020bb444(this);
    }
};

extern "C" {
extern s32 data_027e0000;
extern List data_027e0014[];
extern World *data_0213e440;
extern s32 data_027e1114;
extern s32 data_027e1104;
extern Cam data_02139e74;
extern void *data_02139e64;
extern Save *data_0213e2f4;

void func_020d5880(s32);
void func_020c1560(Obj *);
void func_020c10d4(Obj *);
Node *func_020455a4(void *);
Vec3 func_020c2d3c(Obj *, const Vec2 &);
s32 *func_020c155c(void *);
s32 *func_020c1554(void *);
void func_02085f28(void *, const void *);
void func_020c1524(void *, const void *);
Vec3 func_020b2904(const Vec3 &, const Vec3 &);
Rot func_020c14d4(const Rot &, const Rot &);
void func_02048090(void *, s32, s32, s32, s32, s32);
void func_020c0e70(Obj *);
void func_020bf0b0(Item *, Vec2);
void func_020165bc(void *, u8);
void func_0203efe4(void *, s32, s32);
}

static inline void Flip() {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

/* Camera move towards a position and a rotation: stores the start values and the distances.
   The cast on its call changes the inlining order, and with it the stack slots. */
static inline Obj *Start(Obj *o, const Vec3 &to, const Rot &rot) {
    func_02085f28(o->pos0, func_020c155c(&data_02139e74));
    func_02085f28(o->dpos, &func_020b2904(to, *(Vec3 *) o->pos0));
    func_020c1524(o->rot0, func_020c1554(&data_02139e74));
    func_020c1524(o->drot, &func_020c14d4(rot, *(Rot *) o->rot0));
    return o;
}

/* Per-frame update of the scrolling map view and of its camera transitions */
extern "C" void func_020c2708(Obj *o) {
    s32 i;
    u16 color;

    if (o->f12c->Take()) {
        func_020d5880(0x160);
        func_020c1560(o);
    }
    o->f5b = 0;
    if (o->f60 < o->f64) {
        o->f60++;
    }
    o->f68   = Fx32(o->f60 << 12) / Fx32(o->f64 << 12);
    Vec2 pos = o->f58 ? o->prev : o->pos;
    switch (o->state) {
        case 0:
            func_020c10d4(o);
            if (o->f60 >= o->f64) {
                Flip();
                for (Node *n = func_020455a4(&data_027e0014[data_027e0000]); n != 0; n = n->next) {
                    if (n->obj->type == 2) {
                        n->obj->flags |= 0x82;
                    }
                }
                data_0213e440->player->flags &= ~1;
                Flip();
                o->state = 1;
            }
            break;
        case 1: {
            (void) Start(o, func_020c2d3c(o, pos + Vec2(Fx32(0x58000), Fx32(0x3e000))) + Vec3(Fx32(0), Fx32(0x80000), Fx32(0)),
                         Rot(-data_027e1114, data_027e1104, data_027e1104));
            break;
        }
        case 2:
            break;
        case 3:
            data_0213e440->player->SetAlpha(o->f68 * Fx32(0x1f000));
            if (o->f60 >= o->f64) {
                data_02139e74.SetState(o->mode);
                func_02048090(data_02139e64, 0xc, 1, 0, 0, 0);
            }
            break;
    }
    func_020c0e70(o);
    o->SetBg(pos);
    for (i = 0; i < 6; i++) {
        func_020bf0b0(o->a[i], pos);
    }
    for (i = 0; i < 14; i++) {
        func_020bf0b0(o->b[i], pos);
    }
    o->f124->SetVisible(o->f5a);
    func_020165bc(o->f130, data_0213e2f4->inv.Count());
    Fx32 t   = (Cos(o->angle) + Fx32(0x1000)) >> 1;
    Fx32 inv = Fx32(0x1000 - t.v);
    Fx32 r   = t * Fx32(0) + inv * Fx32(0x1f000);
    Fx32 g   = t * Fx32(0x18000) + inv * Fx32(0x1f000);
    Fx32 b   = t * Fx32(0x7000) + inv * Fx32(0x10000);
    color    = PackRgb555(r, g, b);
    func_0203efe4(&color, 0xa2, 1);
    o->angle += Fx32(0x600);
}
