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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Vec3 {
    s32 x, y, z;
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

struct Path {
    u8 pad[8];
    s32 f8;
    s32 fc;
};

struct Thing {
    u8 pad[0x128];
    u8 f128[8];
    Path *path;
};

struct Slot {
    u8 pad[0x10];
    s32 state;
    u8 pad14[6];
    u8 type;
    u8 pad1b[9];
    Thing *thing;
    u8 pad28[4];
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
};

struct World {
    u8 pad[0xf4];
    s32 id;
};

struct Spot {
    u8 pad[0x19];
    u8 dir;
};

extern "C" {
extern u8 *data_0213df5c;
extern World *data_0213e0a8;
s32 func_0207fbbc(O *o, s32 idx);
void func_02001944(s32);
void func_02001914(void);
s32 func_0209b190(World *, s32);
Spot *func_0209b1f0(World *, s32, u8);
void func_0209afa0(Spot *, Vec3 *);
s32 func_0204cbc0(s32, s32);
void func_02018af0(void *, s32, Vec3 *, s32);

void func_0207f924(O *o, s32 idx, s32 pay) {
    s32 state = o->slots[o->e[idx].slot].state;
    s32 n;
    u8 i;
    Thing *t;

    if ((state == 2 || state == 5) && pay != 0) {
        s32 d = func_0207fbbc(o, idx) * o->e[idx].cnt;
        switch (o->slots[o->e[idx].slot].type) {
            case 1:
                d = (Fx32(d << 12) * Fx32(0x800)).Int();
                break;
            case 4:
                break;
        }
        ((Money *) (data_0213df5c + 0x2f68))->Add(d);
    }
    func_02001944(0);
    t = o->slots[o->e[idx].slot].thing;
    if (t != 0) {
        Vec3 v;
        Path *p = t->path;
        if (p != 0) {
            p->f8 = 0;
            p->fc = 0;
        }
        n   = func_0209b190(data_0213e0a8, 0x12);
        v.x = -0x1000;
        v.y = 0;
        v.z = 0x2d000;
        if (n > 0) {
            if (data_0213e0a8->id == 0xd) {
                for (i = 0; i < n; i++) {
                    Spot *s = func_0209b1f0(data_0213e0a8, 0x12, i);
                    if (s->dir == 5) {
                        func_0209afa0(s, &v);
                        break;
                    }
                }
            } else {
                func_0209afa0(func_0209b1f0(data_0213e0a8, 0x12, func_0204cbc0(0, n - 1)), &v);
            }
        }
        func_02018af0(t->f128, 0x1f, &v, 2);
    }
    func_02001914();
    o->slots[o->e[idx].slot].state = 0;
    o->e[idx].slot                 = 0x3f;
    o->e[idx].kind                 = 0x21;
}
}
