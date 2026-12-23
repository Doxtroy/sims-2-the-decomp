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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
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

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[0x128 - 0xdd];
    void *handlers;
    u8 pad12c[0x214 - 0x12c];
    u8 icon[0xc];
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

enum Mood {
    MOOD_0,
    MOOD_5 = 5
};

struct Stat {
    s32 until;
    u8 pad4[0x10 - 4];
    s32 f10;
    u32 flags;
    u16 f18;
    u8 state;
    u8 level;
    s8 score;
    Mood State() const {
        return (Mood) state;
    }
    bool Has(u32 f) const {
        return (flags & f) != 0;
    }
    void SetFlag(u32 f) {
        flags |= f;
    }
    void ClearFlag(u32 f) {
        flags &= ~f;
    }
    u8 pad1d[0x28 - 0x1d];
    u8 busy : 1;
    u8 rest : 7;
    u8 pad29[3];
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

struct Skills {
    u8 pad0[0xc];
    u8 f24;
    u8 f25;
    u8 f26;
    u8 pad27[0x54 - 0xf];
    s32 rank;
};

enum Place {
    PLACE_0,
    PLACE_1
};

struct Inv {
    u8 place;
    u8 items[0x2b];
    Place GetPlace() const {
        return (Place) place;
    }
};

struct Game {
    u8 pad0[0x18];
    Skills skills;
    u8 pad70[0x2164 - 0x70];
    Bar hp;
    u8 pad216c[0x21dc - 0x216c];
    Stat stats[57];
    u8 pad2ba8[0x2f60 - 0x2ba8];
    Money money;
    u8 pad2f70[0x2f78 - 0x2f70];
    Inv inv;
    u8 pad2fa4[0x4648 - 0x2fa4];
    u8 fade[0x480c - 0x4648];
    s32 now;
};

struct Goal {
    s32 flag;
    u8 who;
    u8 place;
    u8 item;
    u8 pad;
    bool Is(const Actor *a) const {
        return who == a->id;
    }
};

struct Scene {
    u8 pad[0x4c];
    u8 f4c;
};

struct Engine {
    u8 pad[0xda8];
    Scene *scene;
    u8 paddac[0xe38 - 0xdac];
    s32 message;
    s32 param;
    u8 done;
};

struct Cam {
    u8 pad0[0x23c];
    Vec3 *follow;
    u8 pad240[0x264 - 0x240];
    s32 state;
    s32 prev;
};

struct World {
    u8 pad[0xfc];
    u8 *col;
};

struct Battle {
    u8 pad0[0x1c];
    Actor *a;
    Actor *b;
    u8 pad24[0x9c - 0x24];
    u8 bar[0xbc - 0x9c];
    Stat *stat;
    u8 padc0[0xd1 - 0xc0];
    u8 fd1;
    u8 fd2;
    u8 fd3;
    Fx32 hpA;
    Fx32 maxA;
    Fx32 hpB;
    Fx32 maxB;
    u8 pade4[0x10c - 0xe4];
    Vec3 posA;
    Vec3 posB;
};

struct MsgS {
    u16 a;
    u8 b;
    u8 c;
    u16 d;
    u8 e;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 5;
};

struct Msg {
    union {
        MsgS s;
        s32 w[2];
    };
};

extern "C" {
extern Game *data_0213e434;
extern Engine *data_02139fa4;
extern World *data_0213e580;
extern Cam data_02139fb4;
extern Goal data_0212606c[];
extern s8 data_02125e98[][2];

s32 func_02077a48(Inv *, s32);
s32 func_02077a2c(Inv *, s32);
void func_0206466c(Game *, s32, s32);
s32 func_02064644(Game *, s32);
void func_02083b84(Skills *, s32);
void func_020828ac(...);
u16 func_020827a4(Stat *, s32);
void func_020d5680(s32, void *);
void func_02088610(void *, void *, s32, u16, s32);
void func_0208282c(Stat *, s32);
void func_020833ac(Skills *, u32);
s32 func_020480f0(Engine *);
void func_02083bf0(Skills *, s32);
void func_02018af8(void *, s32, void *, s32);
s32 func_0204ca70(s32);
void func_020509e8(s32, s32);
u8 *func_02052258(s32);
void func_02050a3c(u8 *);
void func_02048108(Engine *, s32, s32, Actor *, s32, s32);
void func_020bb50c(Cam *);
void func_0208af5c(u8 *, u8, Fx32);
void func_02084cf8(u8 *);
void func_02071d94(void *);
void func_02046844(void *);

static inline void SendMsg(Actor *pl, u8 e, u16 id) {
    Msg m;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.d  = 0x58;
    m.s.f1 = 0;
    m.s.f2 = 1;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    func_02048108(data_02139fa4, 0xe, 1, pl, m.w[0], m.w[1]);
}

static inline void SendMsg2(Actor *pl, u8 e, u16 id) {
    Msg m;
    m.s.e  = e;
    m.s.f0 = 0;
    m.s.d  = 0x58;
    m.s.f1 = 0;
    m.s.f2 = 0;
    m.s.a  = id;
    m.s.b  = 0;
    m.s.c  = 0;
    func_02048108(data_02139fa4, 0xe, 1, pl, m.w[0], m.w[1]);
}

/* Ends the battle: applies the result to the opponent's stats and to the player's bar, queues the closing
   message, puts both fighters back where they stood and deletes the battle. */
void func_020af9ec(Battle *o) {
    u8 arg  = 0;
    s32 won = 0;

    data_02139fa4->scene->f4c = 1;
    if (o->hpB <= Fx32(0)) {
        Goal *e;
        s32 found = 0;
        for (e = data_0212606c; e->who != 0x3f; e++) {
            if (e->Is(o->b) && e->place == data_0213e434->inv.GetPlace() && func_02077a48(&data_0213e434->inv, e->item) != 0 &&
                func_02077a2c(&data_0213e434->inv, e->item) == 0) {
                if (e->flag != 0x58) {
                    func_0206466c(data_0213e434, e->flag, 1);
                    found = 1;
                }
                break;
            }
        }
        s32 st = o->stat->state;
        if (st == 5) {
            st = 0;
        }
        func_02083b84(&data_0213e434->skills, st);
        if (o->fd1 == 0 || o->fd1 == 2) {
            func_020828ac(o->stat, 5, 0);
        } else {
            func_020828ac(o->stat, 0, 0);
        }
        o->stat->until = data_0213e434->now + 300;
        func_020d5680(func_020827a4(o->stat, 1), &o->b->pos);
        func_02088610(o->b->icon, o->b, 0, o->stat->State(), 0x3c);
        func_0208282c(o->stat, data_02125e98[o->fd1][0]);
        if (!found && !o->stat->Has(2) && o->stat->score >= 100) {
            won = 1;
            o->stat->SetFlag(2);
            o->stat->ClearFlag(4);
            if (o->b->id == 5) {
                func_0206466c(data_0213e434, 0x54, 1);
                data_0213e434->stats[5].f10 = 3;
            }
            func_020833ac(&data_0213e434->skills, o->b->id);
        }
        if (!found && func_020480f0(data_02139fa4) == 0) {
            s32 old = data_0213e434->skills.rank;
            func_02083bf0(&data_0213e434->skills, o->fd1);
            if (old != data_0213e434->skills.rank) {
                Engine *s  = data_02139fa4;
                s->message = 0xc34;
                s->param   = -1;
                s->done    = 0;
            }
        }
        if (data_0213e434->hp.cur < data_0213e434->hp.max * Fx32(0x333)) {
            data_0213e434->hp.Set(data_0213e434->hp.max * Fx32(0x333));
        }
    } else {
        if (o->fd1 == 5 || o->fd1 == 2) {
            func_020828ac(o->stat, 0, 0);
        } else {
            func_020828ac(o->stat, o->stat->state);
        }
        if (data_0213e434->hp.cur < data_0213e434->hp.max * Fx32(0x333) ||
            data_0213e434->hp.cur - Fx32(0x1e000) < data_0213e434->hp.max * Fx32(0x333)) {
            data_0213e434->hp.Set(data_0213e434->hp.max * Fx32(0x333));
        } else {
            data_0213e434->hp.Set(data_0213e434->hp.cur - Fx32(0x1e000));
        }
        func_0208282c(o->stat, data_02125e98[o->fd1][1]);
    }
    func_02018af8(&o->a->handlers, 0x40, &arg, 2);
    if (!won) {
        s32 lvl = o->stat->level;
        s32 msg = 0xc37;
        if (o->hpB <= Fx32(0) && func_02064644(data_0213e434, 0x13) != 0) {
            if (lvl <= 2) {
                if (o->fd1 == 1) {
                    msg = 0xa30;
                } else if (o->fd1 == 3) {
                    msg = 0xa31;
                } else if (o->fd1 == 4) {
                    msg = 0xa32;
                } else {
                    msg = lvl + 0xa2d;
                }
            } else {
                if (o->fd1 == 1) {
                    msg = 0xa33;
                } else if (o->fd1 == 3) {
                    msg = 0xa34;
                } else if (o->fd1 == 4) {
                    msg = 0xa35;
                }
                if (msg != 0xc37) {
                    s32 r    = func_0204ca70(2);
                    s32 n    = lvl >= 5 ? 2 : 1;
                    s32 text = 0xc37;
                    switch (r) {
                        case 0: {
                            s32 amt = (lvl - 2) * 5;
                            func_020509e8(amt, 3);
                            data_0213e434->money.Add(amt);
                            text = 0xa36;
                            break;
                        }
                        case 1: {
                            text  = n == 1 ? 0xa37 : 0xa3a;
                            s32 t = data_0213e434->skills.f26 + n;
                            if (t < 250) {
                                data_0213e434->skills.f26 = t;
                            }
                            break;
                        }
                        case 2: {
                            text  = n == 1 ? 0xa38 : 0xa3b;
                            s32 t = data_0213e434->skills.f24 + n;
                            if (t < 250) {
                                data_0213e434->skills.f24 = t;
                            }
                            break;
                        }
                    }
                    func_02050a3c(func_02052258(text));
                }
            }
        }
        if (msg != 0xc37) {
            SendMsg(o->a, o->b->id, msg);
        } else {
            func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
        }
    } else {
        SendMsg2(o->a, 0x3f, o->b->id + 0xc0);
    }
    func_02018af8(&o->b->handlers, 0x40, &arg, 2);
    data_02139fb4.prev  = data_02139fb4.state;
    data_02139fb4.state = 3;
    func_020bb50c(&data_02139fb4);
    data_02139fb4.follow = &o->a->pos;
    o->a->SetPos(o->posA);
    o->b->SetPos(o->posB);
    o->a->flags &= ~0x40400;
    o->b->flags &= ~0x40400;
    func_0208af5c(data_0213e434->fade, 0, Fx32(0x199));
    func_02084cf8(data_0213e580->col);
    Stat *st = &data_0213e434->stats[o->b->id];
    st->busy = 0;
    if (o != 0) {
        func_02071d94(o->bar);
        func_02046844(o);
    }
}
}
