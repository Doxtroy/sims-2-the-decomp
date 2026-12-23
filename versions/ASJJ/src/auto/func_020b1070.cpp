/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32;
struct Vec3;

extern "C" {
Fx32 func_020b2864(const Fx32 *, Fx32);
Fx32 func_02067194(const Fx32 *, Fx32);
Fx32 func_02067148(const Fx32 *, Fx32);
Fx32 func_020ae010(const Fx32 *, Fx32);
void func_020b2880(Fx32 *, Fx32);
Vec3 func_02015330(const Fx32 &, const Fx32 &, const Fx32 &);
s32 func_020f59a4(s32, s32);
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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(s32 b) const {
        return v > b;
    }
    Fx32 &operator+=(s32 b) {
        v += b;
        return *this;
    }
    Fx32 &operator-=(s32 b) {
        v -= b;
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
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 &operator-=(const Vec3 &b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
    Vec3 &operator*=(const Fx32 &s) {
        func_020b2880(&x, s);
        func_020b2880(&y, s);
        func_020b2880(&z, s);
        return *this;
    }
    /* The operators forward through a few inline levels, and the named vectors below use Plus / Minus / Times / Over:
       the nesting depth decides where the component temporaries sit in the stack frame. */
    Vec3 Add0(const Vec3 &b) const {
        return Add1(b);
    }
    Vec3 Add1(const Vec3 &b) const {
        return func_02015330(func_020b2864(&x, b.x), func_020b2864(&y, b.y), func_020b2864(&z, b.z));
    }
    Vec3 operator+(const Vec3 &b) const {
        return Add0(b);
    }
    Vec3 Sub0(const Vec3 &b) const {
        return Sub1(b);
    }
    Vec3 Sub1(const Vec3 &b) const {
        return func_02015330(func_02067194(&x, b.x), func_02067194(&y, b.y), func_02067194(&z, b.z));
    }
    Vec3 operator-(const Vec3 &b) const {
        return Sub0(b);
    }
    Vec3 Mul0(const Fx32 &b) const {
        return Mul1(b);
    }
    Vec3 Mul1(const Fx32 &b) const {
        return func_02015330(func_02067148(&x, b), func_02067148(&y, b), func_02067148(&z, b));
    }
    Vec3 operator*(const Fx32 &b) const {
        return Mul0(b);
    }
    Vec3 Div0(const Fx32 &b) const {
        return Div1(b);
    }
    Vec3 Div1(const Fx32 &b) const {
        return func_02015330(func_020ae010(&x, b), func_020ae010(&y, b), func_020ae010(&z, b));
    }
    Vec3 operator/(const Fx32 &b) const {
        return Div0(b);
    }
    Vec3 Plus(const Vec3 &b) const {
        return *this + b;
    }
    Vec3 Minus(const Vec3 &b) const {
        return *this - b;
    }
    Vec3 Times(const Fx32 &b) const {
        return *this * b;
    }
    Vec3 Over(const Fx32 &b) const {
        return *this / b;
    }
    bool IsZero() const {
        return x == Fx32(0) && y == Fx32(0) && z == Fx32(0);
    }
};

static inline Vec3 Cross2(const Vec3 &a, const Vec3 &b) {
    return func_02015330(func_02067194(&func_02067148(&a.y, b.z), func_02067148(&a.z, b.y)),
                         func_02067194(&func_02067148(&a.z, b.x), func_02067148(&a.x, b.z)),
                         func_02067194(&func_02067148(&a.x, b.y), func_02067148(&a.y, b.x)));
}
static inline Vec3 Cross1(const Vec3 &a, const Vec3 &b) {
    return Cross2(a, b);
}
static inline Vec3 Cross(const Vec3 &a, const Vec3 &b) {
    return Cross1(a, b);
}

struct C16 {
    u16 v;
};

struct U16Pair {
    u16 a, b;
    U16Pair() {
        u16 *p = (u16 *) this;
        p[0]   = 0;
        p[1]   = 0;
    }
};

struct U8Quad {
    u8 a, b, c, d;
    U8Quad() {
        u8 *p = (u8 *) this;
        p[0]  = 0;
        p[1]  = 0;
        p[2]  = 0;
        p[3]  = 0;
    }
};

struct Col {
    virtual s32 Hit(Col *);
    Vec3 pos;
};

struct Xform {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[4];
    Vec3 vel;
    u8 pad1c[8];
    u8 col[0x78 - 0x24];
    Xform xf;
    const Vec3 &GetPos() const {
        return xf.pos;
    }
};

struct Stat {
    u8 pad0[0x1a];
    u8 state;
};

struct Move {
    u8 pad[0xc];
};

struct Bar {
    Fx32 cur;
    Fx32 max;
    Fx32 GetCur() const {
        return cur;
    }
    Fx32 GetMax() const {
        return max;
    }
};

struct Game {
    u8 pad0[0x2148];
    u8 f2140[0x24];
    Bar hp;
    u8 pad216c[0x4648 - 0x216c];
    u8 fade[4];
};

struct Scene {
    u8 pad0[0x24];
    u8 bar[0x28];
    u8 f4c;
};

struct Engine {
    u8 pad[0xda8];
    Scene *scene;
};

struct Cam {
    Vec3 pos;
    u8 pad0c[0x238 - 0xc];
    Vec3 *f238;
    Vec3 *follow;
    u8 pad240[0x264 - 0x240];
    s32 state;
    s32 prev;
    void SetState(s32 s);
};

struct World;

struct Battle {
    Vec3 cam;
    Vec3 dcam;
    s32 mode;
    Actor *a;
    Actor *b;
    Xform xf;
    Vec3 dpos;
    u8 *bar;
    u8 bar2[0xb8 - 0x9c];
    Move *moves;
    Stat *stat;
    s32 fc0;
    s32 sel;
    s32 fc8;
    s32 timer;
    u8 flags;
    u8 fd1;
    u8 fd2;
    u8 fd3;
    Fx32 hpA;
    Fx32 maxA;
    Fx32 hpB;
    Fx32 maxB;
    u16 snd[8];
    u16 delay[8];
    Vec3 *f104;
    s32 f108;
    Vec3 posA;
    Vec3 posB;
};

extern "C" {
extern Engine *data_02139a84;
extern Game *data_0213df5c;
extern u8 data_021259ac[];
extern Move data_021259d4[][3];
extern World *data_0213e0a8;
extern Cam data_02139a94;
extern s32 data_027e111c;

void func_02071a80(void *, u16);
void func_02072cf0(void *, Fx32, s32);
void func_02082764(Stat *, s32, s32);
void func_020d4f38(s32);
void func_0203ded0(C16, s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
Vec3 func_020b28c0(const Vec3 *, const Vec3 *);
Vec3 func_020b2814(const Vec3 *, const Vec3 *);
void func_01ffc328(Vec3 *);
Fx32 func_01ffc270(const Vec3 *);
Col *func_0200b8ac(void *);
Actor *func_02086d00(World *, Actor *, s32 type = -1, s32 id = -1, Fx32 range = Fx32(0x384000), s32 kind = -1, s32 flag = 1);
Fx32 func_020871cc(World *, const Vec3 *, const Vec3 *);
void func_020b2788(Xform *, const Vec3 *);
void func_02011090(Actor *, s32, s32, s32, s32);
void func_02011080(Actor *, Actor *, s32);
s32 func_0200aac4(Actor *, s32);
void func_0208ae48(u8 *, u8, Fx32);
void func_020bb040(Cam *);
s32 func_020b2730(const Vec3 *, const Vec3 *);
void func_02085e88(Vec3 *, const Vec3 *);
s32 func_020f5c04(s32, s32);
void func_020b05c8(Battle *, s32);
}

inline void Cam::SetState(s32 s) {
    prev  = state;
    state = s;
    func_020bb040(this);
}

static inline Fx32 Atan2(Fx32 x, Fx32 z) {
    return Fx32(func_020f5c04(x.v, z.v));
}

static inline Fx32 GetAngle(const Vec3 &d) {
    return Atan2(d.x, d.z);
}

/* The nesting depth decides where the zeroed pair and quad sit in the stack frame. */
static inline void Load1(u32 k) {
    func_0203ded0(C16(), 0x1694, 0, 0, 0x70, (k + 2) << 4, 0x10, U16Pair(), U8Quad(), 6);
}
static inline void Load2(u32 k) {
    Load1(k);
}
static inline void Load3(u32 k) {
    Load2(k);
}
static inline void Load4(u32 k) {
    Load3(k);
}
static inline void Load5(u32 k) {
    Load4(k);
}
static inline void Load6(u32 k) {
    Load5(k);
}

/* Sets up a battle: health bars, background and moves for the opponent's mood, then places both fighters around their
   midpoint (backing off when the ground trace hits something) and prepares the camera flight to the fight. */
extern "C" void func_020b1070(Battle *o) {
    u32 k;

    Scene *s = data_02139a84->scene;
    o->bar   = s->bar;
    s->f4c   = 0;
    o->maxA  = data_0213df5c->hp.GetMax();
    o->hpA   = data_0213df5c->hp.GetCur();
    o->maxB  = Fx32(0x64000);
    o->hpB   = o->maxB;
    func_02071a80(o->bar2, o->b->id);
    func_02072cf0(o->bar2, o->hpB / o->maxB, 0);
    func_02072cf0(o->bar, o->hpA / o->maxA, 0);
    o->fd1 = o->stat->state;
    k      = o->fd1;
    if (k == 0 || k > 4) {
        k = 0;
        func_02082764(o->stat, 5, 0);
    }
    func_020d4f38(data_021259ac[k]);
    o->moves = data_021259d4[k];
    o->fd2   = data_0213df5c->f2140[k];
    Load6(k);

    o->posA = o->a->xf.pos;
    o->posB = o->b->xf.pos;

    Vec3 mid = func_020b28c0(&o->a->xf.pos, &o->b->xf.pos).Over(Fx32(0x2000));
    Vec3 dir = o->a->GetPos().Minus(mid);
    dir.y    = Fx32(0);
    if (dir.IsZero()) {
        dir.x = Fx32(0x4000);
    } else {
        func_01ffc328(&dir);
        dir *= Fx32(0x4000);
    }
    Vec3 posA = mid.Plus(dir);
    Vec3 posB = mid.Minus(dir);

    Col *cA   = func_0200b8ac(o->a->col);
    Col *cB   = func_0200b8ac(o->b->col);
    Actor *e  = func_02086d00(data_0213e0a8, o->a, 0xb);
    Col *hitA = 0;
    Col *hitB = 0;
    if (e != 0) {
        hitA = func_0200b8ac(e->col);
    }
    e = func_02086d00(data_0213e0a8, o->b, 0xb);
    if (e != 0) {
        hitA = func_0200b8ac(e->col);
    }

    Fx32 dA;
    Fx32 dB;

    cA->pos += posA - o->posA;
    if (cA != 0 && hitA != 0 && cA->Hit(hitA)) {
        dA = Fx32(0);
    } else {
        dA = func_020871cc(data_0213e0a8, &o->posA, &posA);
    }
    cA->pos -= posA - o->posA;
    if (dA != Fx32(0x2000)) {
        Vec3 v = func_020b2814(&posA, &o->posA).Times(dA);
        posA   = o->posA + v;
        posB -= v;
    }
    cB->pos += posB - o->posB;
    if (cB != 0 && hitB != 0 && cB->Hit(hitB)) {
        dB = Fx32(0);
    } else {
        dB = func_020871cc(data_0213e0a8, &o->posB, &posB);
    }
    cB->pos -= posB - o->posB;
    if (dB != Fx32(0x2000)) {
        if (dA == Fx32(0x2000)) {
            Vec3 v = func_020b2814(&posB, &o->posB).Times(dB);
            posB   = o->posB + v;
            posA -= v;
            cA->pos += posA - o->posA;
            Fx32 dC;
            if (cA != 0 && hitB != 0 && cA->Hit(hitA)) {
                dC = Fx32(0);
            } else {
                dC = func_020871cc(data_0213e0a8, &o->posA, &posA);
            }
            cA->pos -= posA - o->posA;
            if (dC != Fx32(0x2000)) {
                posA = mid + dir;
                posB = mid - dir;
            }
        } else {
            posA = mid + dir;
        }
    }
    func_020b2788(&o->a->xf, &posA);
    func_020b2788(&o->b->xf, &posB);
    func_02011090(o->a, 0, 1, 1, 0);
    o->a->vel = Vec3(0, 0, 0);
    func_02011080(o->a, o->b, 0);
    func_02011090(o->b, func_0200aac4(o->b, 1), 0, 1, 0);
    o->b->vel = Vec3(0, 0, 0);
    func_02011080(o->b, o->a, 0);
    func_0208ae48(data_0213df5c->fade, 9, Fx32(0x199));
    o->a->flags |= 0x40400;
    o->b->flags |= 0x40400;

    Vec3 at = func_020b28c0(&o->a->xf.pos, &o->b->xf.pos).Over(Fx32(0x2000));
    at.y += Fx32(0xa000);
    o->f108 = data_02139a94.state;
    o->f104 = data_02139a94.f238;
    data_02139a94.SetState(2);
    data_02139a94.follow = 0;

    Vec3 look = o->b->GetPos().Minus(o->a->GetPos());
    Vec3 up(0, 0x1000, 0);
    Vec3 side(0, 0, 0);
    Vec3 eye(0, 0, 0);
    Vec3 from(0, 0, 0);
    Vec3 to(0, 0, 0);
    Vec3 d0(0, 0, 0);
    Vec3 d1(0, 0, 0);
    func_01ffc328(&look);
    side = Cross(look, up);
    side.y += Fx32(0x400);
    side *= Fx32(0x19000);
    to = func_020b28c0(&o->b->xf.pos, &o->a->xf.pos) / Fx32(0x2000);
    to.y += Fx32(0xa000);
    if (data_02139a94.f238 != 0) {
        from = *data_02139a94.f238;
    } else {
        from = to;
    }
    if (func_020b2730(&from, &o->xf.pos)) {
        func_02085e88(&o->xf.pos, &from);
        o->xf.dirty = 1;
    }
    o->dpos              = func_020b2814(&to, &from) / Fx32(0xf000);
    data_02139a94.follow = &o->xf.pos;
    eye                  = to + side;
    d0                   = data_02139a94.pos - o->xf.GetPos();
    o->cam.x             = GetAngle(d0);
    o->cam.y             = func_01ffc270(&d0);
    o->cam.z             = d0.y;
    d1                   = eye - to;
    o->dcam.x            = GetAngle(d1);
    o->dcam.y            = func_01ffc270(&d1);
    o->dcam.z            = d1.y;
    o->dcam.x            = o->dcam.x - o->cam.x;
    while (o->dcam.x > data_027e111c) {
        o->dcam.x -= data_027e111c;
    }
    while (o->dcam.x < Fx32(-data_027e111c)) {
        o->dcam.x += data_027e111c;
    }
    o->dcam.x = o->dcam.x / Fx32(0xf000);
    o->dcam.y = (o->dcam.y - o->cam.y) / Fx32(0xf000);
    o->dcam.z = (o->dcam.z - o->cam.z) / Fx32(0xf000);
    o->timer  = 0xf;
    func_020b05c8(o, 7);
}
