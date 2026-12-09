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
    bool operator!=(Fx32 b) const {
        return v != b.v;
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

struct Thing {
    u8 pad[0x78];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
};

struct Ev {
    u8 pad[0x13];
    u8 done;
    u8 pad2[0x28 - 0x14];
    s32 id;
    Vec3 pos;
    u8 c[4];
    u8 mode;
};

struct Slot {
    u8 c[21][4];
    s32 n;
};

extern "C" {
void *func_0204688c(s32, s32, s32);
Thing *func_02014c30(void *, s32);
u16 func_020c3fc8(s32 a);
s32 func_020445d8(s32 a);
void func_020c1eb4(Thing *a, s32 b, s32 c, s32 d, s32 e);
extern u8 *data_0213e434;

void func_02026edc(Ev *p) {
    Thing *t;
    t = (Thing *) func_0204688c(0x214, 3, 4);
    if (t != 0) {
        t = func_02014c30(t, p->id);
    }
    if (p->mode == 0) {
        if (p->pos != t->pos) {
            t->pos   = p->pos;
            t->dirty = 1;
        }
    } else {
        s32 id = *(s32 *) (data_0213e434 + 0x44d8);
        if (id != -1) {
            u8 *base = data_0213e434 + 0x41f8;
            Slot *s  = (Slot *) (base + *(s32 *) (base + 0x2e0) * 0x58);
            if (s->n < 14) {
                s32 r      = func_020445d8(func_020c3fc8(id));
                s32 k      = s->n++;
                s->c[k][0] = p->c[0];
                s->c[k][1] = p->c[1];
                s->c[k][2] = p->c[2];
                s->c[k][3] = p->c[3];
                func_020c1eb4(t, p->c[1], p->c[2], p->c[3], r);
            }
        }
    }
    p->done = 1;
}
}
