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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Xform {
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetY(Fx32 y) {
        SetPos(Vec3(pos.x, y, pos.z));
    }
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x1a4 - 0xe0];
    u8 pal[4];
};

struct Spot {
    u8 pad[4];
    Vec3 pos;
};

struct World {
    u8 pad[0xf8];
    Actor *player;
};

struct Cam {
    u8 pad0[0x23c];
    Vec3 *follow;
    u8 pad240[0x26c - 0x240];
    Fx32 f26c;
    Fx32 f270;
    Fx32 f274;
    Fx32 f278;
    void SetZoom(const Fx32 &a, const Fx32 &b, const Fx32 &c, const Fx32 &d) {
        f26c = a;
        f270 = b;
        f274 = c;
        f278 = d;
    }
};

struct Msg03 {
    u8 base[0x10];
    u8 pad[0x30 - 0x10];
    u16 anim;
    u8 rest[0x3c - 0x32];
};

struct Msg21 {
    u8 base[0x10];
    Actor *actor;
    u16 id;
    Actor *arg;
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 f1c;
    u8 pad1e[0x2c - 0x1e];
    s32 f2c;
    u16 f30;
    u8 rest[0x48 - 0x32];
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x30 - 0x1c];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    s32 f1c;
    s32 f20;
    Fx32 a;
    Fx32 b;
    u16 h2c;
    u8 c2e;
    u8 c2f;
    u8 rest[4];
};

struct Mode {
    void (*enter)(Actor *, s32);
    void (*update)(void);
    void (*leave)(void);
};

struct Self {
    void *vt;
    Actor *actor;
    u8 pad8[0x28 - 8];
    u8 mode;
    u8 pad29[3];
    u8 state;
    u8 pad2d[3];
    Xform xf;
    u8 f98;
};

static inline bool IsSpecial(u8 m) {
    switch (m) {
        case 3:
        case 5:
        case 6:
            return true;
    }
    return false;
}

extern "C" {
extern u8 *data_0213e434;
extern World *data_0213e580;
extern Cam data_02139fb4;
extern Mode data_0211e200[];
extern u8 data_0211e1f8[];
void func_0201d124(Msg03 *);
void func_020276c8(Msg21 *);
void func_020269b4(Msg08 *);
void func_02019cdc(Msg10 *);
void func_0201ca08(Msg1b *);
void func_02018888(void *, s32, void *, s32);
void func_020117e8(Actor *, s32, void *, s32);
Spot *func_02014eac(Actor *, const Vec3 *);
void func_02018acc(void *);
s32 func_020d5680(s32, const Vec3 *);
void func_020bbcf0(void *, s32, void *, s32, s32, s32);

s32 func_0202941c(Self *o, s32 msg, Actor *who) {
    u8 m;
    switch (msg) {
        case 10: {
            Msg03 m3;
            Msg21 m21;
            Msg08 m8;
            Msg10 m10;
            Msg1b m1b;
            func_0201d124(&m3);
            func_020276c8(&m21);
            func_020269b4(&m8);
            func_02019cdc(&m10);
            func_0201ca08(&m1b);
            m3.anim = 0x1a;
            func_02018888(who->queue, 3, &m3, 0);
            m21.actor = o->actor;
            m21.id    = 0x34;
            m21.arg   = o->actor;
            func_02018888(who->queue, 0x21, &m21, 0);
            m8.f30 = 0x19;
            m8.f1c = 0;
            m8.f2c = 0;
            func_02018888(who->queue, 8, &m8, 0);
            m3.anim = 0x18;
            func_02018888(who->queue, 3, &m3, 0);
            m21.id  = 0x33;
            m21.arg = o->actor;
            func_02018888(who->queue, 0x21, &m21, 0);
            m10.pos = o->actor->pos;
            func_020117e8(who, 0x10, &m10, 0);
            Spot *s = func_02014eac(o->actor, &who->pos);
            m1b.pos = s->pos;
            m1b.a   = Fx32(0x1000);
            m1b.c2e = 1;
            func_020117e8(who, 0x1b, &m1b, 0);
            func_02018acc(&m1b);
            func_02018acc(&m10);
            func_02018acc(&m8);
            func_02018acc(&m21);
            func_02018acc(&m3);
            return 0;
        }
        case 0x33:
            ((Money *) (data_0213e434 + 0x2F60))->Add(-1);
            func_020d5680(0x15c, &o->actor->pos);
            o->xf.SetPos(o->actor->pos);
            o->xf.SetY(o->xf.pos.y + Fx32(0x7000));
            data_02139fb4.follow = &o->xf.pos;
            data_02139fb4.f26c   = Fx32(0x7000);
            data_02139fb4.f270   = Fx32(0x4000);
            data_02139fb4.f274   = Fx32(0xb000);
            data_02139fb4.f278   = Fx32(0x7000);
            m                    = o->mode;
            if (IsSpecial(m)) {
                data_0211e200[m].leave();
            }
            data_0211e200[o->mode].enter(o->actor, 0);
            o->state = 2;
            return 0;
        case 0x34:
            data_0211e200[o->mode].leave();
            o->state = 0;
            func_020bbcf0(o->actor->pal, 1, data_0211e1f8, 8, 0, 0);
            data_02139fb4.follow = &data_0213e580->player->pos;
            data_02139fb4.f26c   = Fx32(0x2a000);
            data_02139fb4.f270   = Fx32(0x9000);
            data_02139fb4.f274   = Fx32(0x10000);
            data_02139fb4.f278   = Fx32(0x1e000);
            data_0211e200[o->mode].enter(o->actor, 1);
            data_0211e200[o->mode].update();
            o->f98 = 1;
            return 0;
    }
    return 0;
}
}
