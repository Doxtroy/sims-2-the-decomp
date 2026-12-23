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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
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
    Vec3() {}
    Vec3(const Fx32 &a, const Fx32 &b, const Fx32 &c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Actor {
    u8 pad0[0x1f8];
    u16 done : 1;
    u16 rest : 15;
};

struct Stat {
    u8 pad0[0x1a];
    u8 f1a;
    u8 f1b;
    s8 f1c;
};

struct Move {
    u16 f0;
    u16 anim;
    u8 pad[8];
};

struct Snd {
    u16 id;
    u16 delay;
};

struct Sub {
    virtual void f0();
};

struct Bar {
    Fx32 cur;
    Fx32 max;
    void Set(Fx32 x) {
        cur = x;
        if (cur < Fx32(0)) {
            cur = Fx32(0);
        }
        const Fx32 &m = max;
        if (cur > m) {
            cur = m;
        }
    }
};

struct Game {
    u8 pad[0x2164];
    Bar hp;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
};

struct Xform {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Battle {
    Vec3 cam;
    Vec3 dcam;
    s32 mode;
    Actor *a;
    Actor *b;
    Xform xf;
    Vec3 dpos;
    u8 pad98[4];
    Sub sub;
    u8 pada0[0xb8 - 0xa0];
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
};

extern "C" {
extern Pad *data_02139e8c;
extern u8 data_02125e7c[];
extern Game *data_0213e434;

void func_020af9ec(Battle *);
void func_020b04b4(Battle *);
void func_020b0780(Battle *, s32);
s32 func_0204ca70(s32);
s32 func_0200aac4(Actor *, s32);
void func_02011090(Actor *, s32, s32, s32, s32);
Snd *func_020826f0(Stat *, s32, s32);
void func_020d59bc(s32);

static inline void Queue(Battle *o, u16 id, u16 delay) {
    s32 i;
    if (id == 0x2a0) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (o->delay[i] == 0) {
            if (id < 0x2a0) {
                o->snd[i]   = id;
                o->delay[i] = delay + 1;
            }
            return;
        }
    }
}

void func_020b0c84(Battle *o) {
    s32 i;

    if (data_02139e8c->pressed & 2) {
        func_020af9ec(o);
        return;
    }
    switch (o->mode) {
        case 0:
        case 1:
            break;
        case 7:
            o->cam.x += o->dcam.x;
            o->cam.y += o->dcam.y;
            o->cam.z += o->dcam.z;
            {
                const Vec3 &q = o->xf.pos;
                o->xf.SetPos(q + o->dpos);
            }
            func_020b04b4(o);
            o->timer--;
            if (o->timer == 0) {
                func_020b0780(o, 2);
            }
            break;
        case 2:
            o->timer--;
            if (o->timer == 0) {
                s32 n = o->stat->f1c;
                if (func_0204ca70(100) < data_02125e7c[o->fd2] - n / 5) {
                    func_020b0780(o, 3);
                } else {
                    func_020b0780(o, 4);
                }
            } else if (o->b->done == 1) {
                func_02011090(o->b, func_0200aac4(o->b, 1), 0, 1, 0);
            }
            break;
        case 3:
            if (o->b->done == 1) {
                func_020b0780(o, 2);
            }
            break;
        case 4:
            if (o->b->done == 1) {
                s32 idx = o->stat->f1a * 3;
                idx += o->sel;
                Snd *s = func_020826f0(o->stat, idx, 1);
                Queue(o, s->id, s->delay);
                func_02011090(o->b, o->moves[o->sel].anim + 1, 1, 1, 0);
            }
            o->timer--;
            if (o->timer == 0) {
                if (o->mode == 1 && o->sel == 3) {
                    func_020b0780(o, 5);
                } else {
                    if (o->sel == 3) {
                        o->sel = func_0204ca70(0xff) & 1;
                        if (o->sel == 3) {
                            o->sel++;
                        }
                    }
                    func_020b0780(o, 6);
                }
            }
            break;
        case 5:
        case 6:
            if (o->a->done == 1) {
                o->flags |= 1;
                func_02011090(o->a, 0, 1, 1, 0);
            }
            if (o->b->done == 1) {
                o->flags |= 2;
                func_02011090(o->b, func_0200aac4(o->b, 1), 1, 1, 0);
            }
            if ((o->flags & 1) && (o->flags & 2)) {
                if (o->hpA <= Fx32(0) || o->hpB <= Fx32(0)) {
                    func_020af9ec(o);
                    return;
                }
                func_020b0780(o, 2);
            }
            break;
    }
    data_0213e434->hp.Set(o->hpA);
    o->sub.f0();
    if (o->mode != 7) {
        if (data_02139e8c->held & 0x200) {
            o->cam.x += Fx32(0x199);
            func_020b04b4(o);
        } else if (data_02139e8c->held & 0x100) {
            o->cam.x -= Fx32(0x199);
            func_020b04b4(o);
        }
    }
    for (i = 0; i < 8; i++) {
        if (o->delay[i] != 0) {
            o->delay[i]--;
            if (o->delay[i] == 0) {
                func_020d59bc(o->snd[i]);
            }
        }
    }
}
}
