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
extern u8 *data_0213e2f4;
extern World *data_0213e440;
extern s32 data_027e0000;
void func_01ffabc8(void *, s32, s32);
void func_0207cd78(u8 *);
void func_0208b35c(Handler *, s32);
s32 func_0209b2b8(World *, s32);
Spot *func_0209b318(World *, s32, u8);
void func_0209b0c8(Spot *, Vec3 *);
s32 func_0204cb3c(s32, s32);
s32 func_020734e4(u8 *, s32);
s32 func_0207f9dc(u8 *, s32);
void func_0201c990(Msg1b *);
void func_02019684(Msg1e *);
void func_020117e8(Obj *, s32, void *, void *);
void func_02011090(Obj *, s32, s32, s32, s32);
void func_02018acc(void *);

s32 func_02093218(Handler *h, s32 idx) {
    if (h->buf[idx] == 0x4f) {
        Money *m = (Money *) (data_0213e2f4 + 0x2F60);
        if (m->cur >= 1500) {
            s32 n;
            m->Add(-1500);
            func_0207cd78(data_0213e2f4 + 0x21dc);
            func_0208b35c(h, 0x4f);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            n = func_0209b2b8(data_0213e440, 0x12);
            Vec3 v(0, 0, 0);
            if (n > 0) {
                Spot *s = func_0209b318(data_0213e440, 0x12, func_0204cb3c(0, (u8) (n - 1)));
                func_0209b0c8(s, &v);
                if (func_020734e4(data_0213e2f4 + 0x41f8, s->dir) != 0 && func_0207f9dc(data_0213e2f4 + 0x21dc, s->dir) != 0) {
                    ((Slot *) (data_0213e2f4 + 0x21dc))[h->obj->id].f8 = s->dir;
                    ((Slot *) (data_0213e2f4 + 0x21dc))[h->obj->id].fc = s->arg;
                }
            }
            Msg1b a;
            Msg1e b;
            func_0201c990(&a);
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
