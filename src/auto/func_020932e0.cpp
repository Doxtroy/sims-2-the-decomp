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

struct Slot {
    u8 pad[8];
    s32 f8;
    s32 fc;
    u8 pad10[0x2c - 0x10];
};

struct Obj {
    u8 pad0[0xa];
    u16 id;
    u8 pad1[0xe0 - 0xc];
    u8 flags[8];
};

struct Handler {
    u8 pad[4];
    Obj *obj;
    s32 n;
    s32 cur;
    u8 buf[1];
};

struct World;

struct Spot {
    u8 pad[0x19];
    u8 dir;
    u8 arg;
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 rest[0x34 - 0x1c];
};

struct Msg1e {
    u8 raw[0x1c];
};

extern "C" {
extern u8 *data_0213e434;
extern World *data_0213e580;
extern s32 data_027e0000;
void func_01ffabc8(void *, s32, s32);
void func_0207cdf0(u8 *);
void func_0208b3d4(Handler *, s32);
s32 func_0209b380(World *, s32);
Spot *func_0209b3e0(World *, s32, u8);
void func_0209b190(Spot *, Vec3 *);
s32 func_0204cbb4(s32, s32);
s32 func_0207355c(u8 *, s32);
s32 func_0207fa54(u8 *, s32);
void func_0201ca08(Msg1b *);
void func_02019684(Msg1e *);
void func_020117e8(Obj *, s32, void *, void *);
void func_02011090(Obj *, s32, s32, s32, s32);
void func_02018acc(void *);

s32 func_020932e0(Handler *h, s32 idx) {
    if (h->buf[idx] == 0x4f) {
        Money *m = (Money *) (data_0213e434 + 0x2F60);
        if (m->cur >= 1500) {
            s32 n;
            m->Add(-1500);
            func_0207cdf0(data_0213e434 + 0x21dc);
            func_0208b3d4(h, 0x4f);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            n = func_0209b380(data_0213e580, 0x12);
            Vec3 v(0, 0, 0);
            if (n > 0) {
                Spot *s = func_0209b3e0(data_0213e580, 0x12, func_0204cbb4(0, (u8) (n - 1)));
                func_0209b190(s, &v);
                if (func_0207355c(data_0213e434 + 0x41f8, s->dir) != 0 && func_0207fa54(data_0213e434 + 0x21dc, s->dir) != 0) {
                    ((Slot *) (data_0213e434 + 0x21dc))[h->obj->id].f8 = s->dir;
                    ((Slot *) (data_0213e434 + 0x21dc))[h->obj->id].fc = s->arg;
                }
            }
            Msg1b a;
            Msg1e b;
            func_0201ca08(&a);
            a.pos = v;
            func_02019684(&b);
            func_01ffabc8(h->obj->flags, 8, 1);
            func_020117e8(h->obj, 0x1e, &b, 0);
            func_02011090(h->obj, 0, 1, 1, 0);
            func_020117e8(h->obj, 0x1b, &a, 0);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_02018acc(&b);
            func_02018acc(&a);
            return 4;
        }
    }
    return 0;
}
}
