/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5c04(s32, s32);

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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator*(s32 n) const {
        return Fx32((s32) (((s64) v * (n << 12) + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() :
        x(0),
        y(0) {}
    Vec2(const Fx32 &ax, const Fx32 &ay) :
        x(ax),
        y(ay) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator*(const Fx32 &b) const {
        return Vec2(x * b, y * b);
    }
    Vec2 operator*(s32 n) const {
        return Vec2(x * n, y * n);
    }
    Vec2 &operator+=(const Vec2 &b) {
        *this = Vec2(x + b.x, y + b.y);
        return *this;
    }
    Fx32 LenSq() const {
        return x * x + y * y;
    }
};

struct R4 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x1a];
};

struct Anim {
    u16 a[4];
};

struct Spr {
    virtual void f0();
    virtual void Release();
    u8 pad4[0x50 - 0x4];
    Vec2 pos;
};

struct Ent {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 f0f;
};

struct Sim {
    Spr *spr;
    Fx32 speed;
    Fx32 rot;
    Fx32 turn;
    u8 timer;
    u8 target;
    u8 x;
    u8 y;
    u8 dirty;
    u8 pad15[3];
};

struct Obj {
    u8 pad0[0x28];
    Ent e[3];
    Sim s[8];
    u8 pad118[0xc9f4 - 0x118];
    u8 state;
    u8 mode;
    u8 padc9f6[0xc9fa - 0xc9f6];
    u8 c9fa;
    u8 padc9fb[0xca0c - 0xc9fb];
    u8 who;
    u8 ca0d;
};

extern "C" {
extern Tbl data_ov000_0214e6f8[];
extern Anim data_ov000_0214e4f4[];
extern s16 data_0212ae60[];
extern Fx32 data_027e1104;
extern Fx32 data_027e110c;
extern Fx32 data_027e111c;
void func_ov000_02149990(Obj *, s32, s32, R4);
void func_ov000_02149e90(Obj *, s32, s32);
void func_ov000_0214a5d8(Obj *, s32);
void func_ov000_02149dc0(Obj *, s32, s32);
void func_02016700(Spr *, void *);
void func_02015570(Spr *, Fx32, Fx32, s16);
s32 func_0204cbc0(s32, s32);
Fx32 func_020ae06c(const Vec2 *);
void func_020ae038(Fx32 *, double);
s32 func_02067128(const Fx32 *, Fx32);
void func_0201534c(Fx32 *, s32);
Fx32 func_020ae010(const Fx32 *, Fx32);
void func_020adfa0(Vec2 *, const Fx32 *);
void func_020adf78(Vec2 *);
}

static inline R4 GetRect(const Tbl *t) {
    R4 r;
    r.x = t->x0 - t->x1;
    r.y = t->y0 - t->y1;
    r.w = t->w;
    r.h = t->h;
    return r;
}

/* The nesting depth of the inline helpers only decides where their temporaries sit in the frame. */
static inline R4 ZeroRect() {
    R4 r = {0, 0, 0, 0};
    return r;
}

static inline R4 ZeroRect2() {
    return ZeroRect();
}

static inline R4 ZeroRect3() {
    return ZeroRect2();
}

static inline R4 ZeroRect4() {
    return ZeroRect3();
}

static inline R4 ZeroRect5() {
    return ZeroRect4();
}

static inline R4 ZeroRect6() {
    return ZeroRect5();
}

static inline R4 ZeroRect7() {
    return ZeroRect6();
}

static inline void DrawRect(Obj *o, R4 rc) {
    s32 x, y;
    s32 x0 = rc.x >> 3;
    s32 y0 = rc.y >> 3;
    s32 w  = (rc.w + 7) >> 3;
    s32 h  = (rc.h + 7) >> 3;
    for (y = 0; y <= h; y++) {
        for (x = 0; x <= w; x++) {
            func_ov000_02149e90(o, x0 + x, y0 + y);
        }
    }
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(func_020f5c04(y.v, x.v));
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < data_027e1104.v) {
        a.v += data_027e110c.v;
    }
    while (a.v > data_027e110c.v) {
        a.v -= data_027e110c.v;
    }
    return a;
}

static inline Fx32 Sin(const u16 &i) {
    return Fx32(data_0212ae60[(i >> 4) * 2]);
}

static inline Fx32 Cos(const u16 &i) {
    return Fx32(data_0212ae60[(i >> 4) * 2 + 1]);
}

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
}

static inline Fx32 Recip(const Fx32 &a) {
    Fx32 one;
    func_0201534c(&one, 1);
    return func_020ae010(&one, a);
}

static inline void Normalize(Vec2 *v) {
    Fx32 len = func_020ae06c(v);
    Fx32 eps;
    func_020ae038(&eps, 0.0002f);
    if (func_02067128(&len, eps)) {
        Fx32 inv = Recip(len);
        func_020adfa0(v, &inv);
    } else {
        func_020adf78(v);
    }
}

static inline void Norm2(Vec2 *v) {
    Normalize(v);
}

static inline void Norm3(Vec2 *v) {
    Norm2(v);
}

static inline void Norm4(Vec2 *v) {
    Norm3(v);
}

static inline void Norm5(Vec2 *v) {
    Norm4(v);
}

/* Moves one sim: refills the station it works at, walks it there, or lets it wander off screen when it has none. */
extern "C" void func_ov000_0214a7fc(Obj *o, s32 idx) {
    Sim *s = &o->s[idx];

    if ((o->mode == 6 || o->mode == 7) && o->ca0d == idx) {
        return;
    }
    if (o->state > 2) {
        s->dirty  = 0;
        s->target = 3;
    }
    if (s->dirty == 1) {
        Ent *e = &o->e[s->target];
        if (e->type != 5 && e->f0c < 0xa00 && (o->mode != 3 || o->who != s->target)) {
            e->f0c += 5;
            if (e->f0c < 0xa00) {
                return;
            }
            e->f0c = 0xa00;
            if (o->e[s->target].f0f != 0) {
                func_ov000_02149990(o, s->target, 0, ZeroRect7());
                DrawRect(o, GetRect(&data_ov000_0214e6f8[o->e[s->target].type]));
            }
            func_ov000_0214a5d8(o, idx);
            return;
        } else {
            func_ov000_0214a5d8(o, idx);
            return;
        }
    }
    if (s->target == 3 || o->e[s->target].type == 5 || o->e[s->target].f0c >= 0xa00 || (o->mode == 3 && o->who == s->target) ||
        o->state > 2) {
        func_ov000_0214a5d8(o, idx);
    }
    if (s->target != 3) {
        Vec2 d;
        d.x = Fx32(s->x << 12) - s->spr->pos.x;
        d.y = Fx32(s->y << 12) - s->spr->pos.y;
        if (d.LenSq() < Fx32(0xc8000)) {
            s->dirty = 1;
            if (o->c9fa == 0) {
                func_ov000_02149dc0(o, 7, 2);
            }
            u32 dir = ((s->rot * Fx32(0x145f)).v >> 12) & 7;
            func_02016700(s->spr, &data_ov000_0214e4f4[dir]);
            if (((dir + 2) & 7) <= 4) {
                func_02015570(s->spr, Fx32(0xe66), Fx32(0xe66), 0);
            } else {
                func_02015570(s->spr, Fx32(-0xe66), Fx32(0xe66), 0);
            }
        } else {
            s->timer--;
            if (s->timer == 0) {
                s->timer  = func_0204cbc0(10, func_0204cbc0(10, 0x28));
                s->turn   = Fx32(func_0204cbc0(0x23, 0xd5));
                Fx32 ang  = Fx32(0x1921) - Atan2(d.x, d.y);
                Fx32 diff = Wrap(ang - s->rot);
                if (diff.v > data_027e111c.v) {
                    s->turn = -s->turn;
                }
            }
            s->rot = Wrap(s->rot + s->turn);
            u16 a  = (s->rot * Fx32(0x28be)).v;
            s->spr->pos.x += Cos(a) * s->speed;
            s->spr->pos.y += Sin(a) * s->speed;
            func_02015570(s->spr, Fx32(0x1000), Fx32(0x1000), a - 0x4000);
        }
    } else {
        Vec2 d;
        d.x = s->spr->pos.x - Fx32(0x80000);
        d.y = s->spr->pos.y - Fx32(0x60000);
        Fx32 len;
        len = Abs(d.x * d.x) + Abs(d.y * d.y);
        if (len < Fx32(0x2000)) {
            d.x = Fx32(0x1000);
            d.y = Fx32(0);
        } else {
            Norm5(&d);
        }
        s->spr->pos += d * s->speed * 2;
        s->rot = Fx32(0x1921) - Atan2(d.x, d.y);
        func_02015570(s->spr, Fx32(0x1000), Fx32(0x1000), (s->rot * Fx32(0x28be)).v - 0x4000);
        if (s->spr->pos.x < Fx32(-0x10000) || s->spr->pos.x > Fx32(0x110000) || s->spr->pos.y < Fx32(-0x10000) ||
            s->spr->pos.y > Fx32(0xd0000)) {
            if (s->spr != 0) {
                s->spr->Release();
            }
            s->spr = 0;
        }
    }
}
