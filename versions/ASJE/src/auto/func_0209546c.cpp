/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    Fx32 Abs() const {
        if (*this < Fx32(0)) {
            return -*this;
        }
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
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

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

struct Box {
    Fx32 v[6];
};

struct Tri;

struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
    bool Ok() const {
        return dist < Fx32(0x2000);
    }
};

struct Col {
    u8 pad[0x38];
    void *mesh;
};

struct Obj {
    u8 pad0[0xa];
    u16 id;
    u8 pad1[0x78 - 0xc];
    Vec3 pos;
};

struct World {
    u8 pad[0xf4];
    s32 mode;
    Obj *player;
    Col *col;
};

struct Handler {
    u8 pad[4];
    Obj *obj;
    s32 n;
    s32 cur;
    u8 buf[1];
};

struct Blk {
    u8 raw[0x1c];
    u16 v;
    u8 rest[0x4c - 0x1e];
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
extern u8 *data_0213e2f4;
extern World *data_0213e440;
extern s32 data_02139e64;
extern s32 data_027e0000;
s32 func_01ffaf60(void *, s32, s32);
void func_01ffabc8(void *, s32, s32);
void func_0208b35c(Handler *, s32);
s32 func_02063e30(u8 *, s32);
void func_0207c2f8(u8 *);
void func_02095be4(Handler *, Obj *);
void func_020d99c4(Box *out, const Vec3 *c, const Vec3 *h);
void func_01ffc54c(void *a, Box *b, const Vec3 *dir, Hit *hit);
s32 func_0208b0d0(Handler *, s32);
void func_020d5880(s32);
void func_0200fb30(Obj *, s32, s32);
void func_0202693c(Blk *);
void func_020117e8(Obj *, s32, Blk *, void *);
void func_02048090(s32, s32, s32, void *, s32, s32);
void func_02018acc(Blk *);
s32 func_0207303c(u8 *);
s32 func_020645cc(u8 *, s32);
s32 func_02082df0(u8 *, s32);
void func_02018af8(void *, s32, void *, s32);
void func_020829c4(u8 *, s32, s32 *, u8 *);
void func_02082a1c(u8 *, s32, s32, s32);
void func_020847fc(Col *, u8);
void func_020586a4(s32, s32, s32, s32, s32, s32);
void func_0207f5c4(u8 *, s32);
void func_0207fe3c(u8 *, s32, s32);

static inline void MakeBox(Box *b, const Vec3 &c, const Vec3 &h) {
    func_020d99c4(b, &c, &h);
}

static inline void SendMsg(Obj *pl) {
    Msg m;
    m.s.f0 = 0;
    m.s.f1 = 0;
    m.s.e  = 0xd;
    m.s.d  = 0x58;
    m.s.f2 = 1;
    m.s.a  = 0xc35;
    m.s.b  = 0;
    m.s.c  = 0;
    func_02048090(data_02139e64, 0xe, 1, pl, m.w[0], m.w[1]);
}

s32 func_0209546c(Handler *h, s32 idx) {
    u8 *e;
    u8 *g;
    s32 cost;
    u8 flag;
    Blk b;

    e = data_0213e2f4 + 0x21dc + h->obj->id * 0x2c;
    *(u32 *) (e + 0x14) |= 1;
    switch (h->buf[idx]) {
        case 0x5c:
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            if (func_01ffaf60((u8 *) h->obj + 0xe0, 8, 0) != 0) {
                func_01ffabc8((u8 *) h->obj + 0xe0, 8, 1);
                func_0208b35c(h, 0x5c);
            }
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            return 4;
        case 0x4e:
            if (func_02063e30(data_0213e2f4 + 0x4620, data_0213e440->mode) != 0) {
                return 0;
            }
            func_0207c2f8(data_0213e2f4 + 0x21dc);
            h->n   = 0;
            h->cur = 0;
            func_02095be4(h, h->obj);
            return 4;
        case 3: {
            Obj *o  = h->obj;
            Obj *pl = data_0213e440->player;
            Fx32 dy = pl->pos.y - o->pos.y;
            if (dy.Abs() < Fx32(0x2000)) {
                Vec3 p = Id(data_0213e440->player->pos);
                Vec3 dir(0, 0, 0);
                Vec3 c = Id(p);
                Box box;
                Hit hit;
                c.y += Fx32(0x4000);
                dir = h->obj->pos - data_0213e440->player->pos;
                MakeBox(&box, c, Vec3(0x1000, 0x1000, 0x1000));
                func_01ffc54c(data_0213e440->col->mesh, &box, &dir, &hit);
                if (!hit.Ok()) {
                    return func_0208b0d0(h, idx);
                }
            }
            func_020d5880(0x171);
            return 0;
        }
        case 5:
            func_0200fb30(data_0213e440->player, 1, 0);
            func_0202693c(&b);
            b.v = 0;
            func_020117e8(data_0213e440->player, 8, &b, 0);
            func_02048090(data_02139e64, 0xd, 1, h->obj, 0, 0);
            func_02018acc(&b);
            return 0;
        case 6:
            if (h->obj->id == 0xd && func_0207303c(data_0213e2f4 + 0x41f8) == 0 && func_020645cc(data_0213e2f4, 0x26) != 0) {
                SendMsg(data_0213e440->player);
            } else {
                if (func_02082df0(data_0213e2f4 + 0x2fa4, h->obj->id) == 0) {
                    func_0208b35c(h, 6);
                }
                func_02018af8((u8 *) h->obj + 0x128, 0xb, data_0213e440->player, 2);
            }
            return 5;
        case 7:
            func_020829c4(data_0213e2f4 + 0x2fa4, h->obj->id, &cost, &flag);
            g = data_0213e2f4;
            if (*(s32 *) (g + 0x2f60) >= cost) {
                func_02082a1c(g + 0x2fa4, h->obj->id, 0, 0);
                h->n   = 0;
                h->cur = 0;
                ((Money *) (data_0213e2f4 + 0x2F60))->Add(-cost);
                if (flag != 0) {
                    func_020847fc(data_0213e440->col, flag);
                }
                func_02095be4(h, h->obj);
                return 4;
            }
            func_020586a4(data_02139e64, 0x139, -1, 0, 0, 1);
            return 0;
        case 0x2d:
            func_02048090(data_02139e64, 0x29, 1, 0, h->obj->id, 0);
            return 6;
        case 0x2e:
            func_0207f5c4(data_0213e2f4 + 0x21dc, (u8) h->obj->id);
            h->n   = 0;
            h->cur = 0;
            return 4;
        case 0x48:
            func_0207fe3c(data_0213e2f4 + 0x21dc, (u8) h->obj->id, 0);
            h->n   = 0;
            h->cur = 0;
            return 4;
    }
    return 0;
}
}
