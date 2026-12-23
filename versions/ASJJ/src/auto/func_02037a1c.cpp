/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
};

struct Actor {
    u8 pad0[0xc];
    u16 kind;
    u8 pad1[0x78 - 0xe];
    Vec3 pos;
    u8 pad2[0x148 - 0x84];
    s8 f148;
    u8 pad3[0x1f8 - 0x149];
    u16 done : 1;
    u16 rest : 15;
    u8 pad4[0x1fe - 0x1fa];
    u16 anim;
};

struct Input {
    u8 pad0[4];
    s32 f4;
    u8 pad1[4];
    Actor *target;
    u8 pad2;
    u8 f11;
    u8 f12;
};

struct Self {
    void *vt;
    Actor *owner;
    u8 pad0[0x2c - 8];
    s32 f2c;
    u8 pad1;
    u8 f31;
    u8 pad2[2];
    Input *in;
};

struct Spray {
    u8 pad0[0x30];
    Fx32 f30;
    Fx32 f34;
    Fx32 f38;
    Fx32 f3c;
    u8 pad1[0x1d4 - 0x40];
    u8 on;
};

struct Arg {
    Actor *who;
    s32 v;
};

struct Game {
    u8 pad0[0x18];
    Fx32 f18;
    Fx32 f1c;
    u8 pad1[0x2160 - 0x20];
    u8 f2158;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
};

struct Cam {
    u8 pad0[0x264];
    s32 cur;
    s32 prev;
    void Set(s32 x);
};

extern "C" void func_020bb040(Cam *);

inline void Cam::Set(s32 x) {
    prev = cur;
    cur  = x;
    func_020bb040(this);
}

extern "C" {
extern Cam data_02139a94;
extern Spray **data_0213e094;
extern Game *data_0213df5c;
extern Pad *data_0213996c;

void func_02032780(Actor *, s32, s32);
void func_02031f74(Actor *, s32);
void func_02010f18(Actor *, Vec3 *, s32);
s32 func_02083200(Spray **, s32);
void func_020831ac(Spray **, s32, Arg *);
void func_02011090(Actor *, s32, s32, s32, s32);

void func_02037a1c(Self *o) {
    if (o->f31 != 0) {
        func_02032780(o->owner, 1, 0);
    } else {
        func_02031f74(o->owner, 1);
    }
    if (o->in != NULL && o->in->target != NULL && o->in->target->f148 == 1 && o->in->target->kind == 0xb) {
        o->in->target = 0;
        data_02139a94.Set(o->f2c);
        o->in->f4 = -1;
    }
    if (o->in != NULL && o->in->target != NULL) {
        func_02010f18(o->owner, &o->in->target->pos, 0);
    }
    if (o->in != NULL) {
        if (o->in->f12 != 0 && func_02083200(data_0213e094, 1) == 2) {
            Actor *t = o->in->target;
            if (t != NULL) {
                Arg a;
                a.who = t;
                a.v   = 0x64;
                func_020831ac(data_0213e094, 1, &a);
            }
        }
        if (o->in->f11 != 0 && data_0213df5c->f18 > Fx32(0)) {
            Spray *s = data_0213e094[func_02083200(data_0213e094, 3)];
            s->on    = 1;
            s->f38   = (data_0213df5c->f1c * Fx32(0xa000) + Fx32(0x199)) * Fx32(8);
            s->f3c   = (data_0213df5c->f1c * Fx32(0xa000) + Fx32(0x199)) * Fx32(8);
            s->f30   = Fx32(0x40) + Fx32(0x2000) / (data_0213df5c->f1c + Fx32(0x28));
            s->f34   = Fx32(0x10);
            data_0213df5c->f18 -= Fx32(0x199);
            data_0213df5c->f1c -= Fx32(0x800);
            if (data_0213df5c->f1c <= Fx32(0)) {
                data_0213df5c->f1c = Fx32(0);
            }
        } else {
            data_0213e094[func_02083200(data_0213e094, 3)]->on = 0;
        }
    }
    if (data_0213996c->pressed & 2) {
        data_0213df5c->f2158 = !data_0213df5c->f2158;
    }
    if (data_0213996c->held & 0xf0) {
        if (data_0213df5c->f2158 == 0) {
            if (o->owner->anim != 0x41) {
                func_02011090(o->owner, 0x41, 1, 1, 0);
            }
        } else {
            if (o->owner->anim != 0x42) {
                func_02011090(o->owner, 0x42, 1, 1, 0);
            }
        }
    } else {
        if (data_0213996c->held & 1) {
            func_02011090(o->owner, 0x45, 1, 1, 0);
        }
        if (o->owner->anim == 0x41 || o->owner->anim == 0x42 || o->owner->done == 1) {
            func_02011090(o->owner, 0x44, 1, 1, 0);
        }
    }
}
}
