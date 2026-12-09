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

struct World {
    u8 pad[0xf4];
    s32 id;
};

struct Pair {
    u8 id;
    u8 used;
};

extern "C" {
void *func_0204688c(s32, s32, s32);
Thing *func_02014c30(void *, s32);
void func_02001944(s32);
void func_02001914(void);
s32 func_0209b380(World *, s32);
s32 func_0204cbb4(s32, s32);
void *func_0209b3e0(World *, s32, u8);
void func_0209b190(void *, Vec3 *);
extern World *data_0213e580;

void func_020743a0(Pair *a, s32 id, s32 n) {
    u8 i;
    for (i = 0; i < 30; i++) {
        if (a[i].used == 0) {
            a[i].id   = id;
            a[i].used = 1;
            n--;
            if (id == data_0213e580->id) {
                s32 cnt;
                func_02001944(0);
                cnt = func_0209b380(data_0213e580, 0xb);
                if (cnt > 0) {
                    Vec3 v;
                    Thing *t;
                    void *q = func_0209b3e0(data_0213e580, 0xb, func_0204cbb4(0, cnt - 1));
                    v.x.v   = 0;
                    v.y.v   = 0;
                    v.z.v   = 0;
                    func_0209b190(q, &v);
                    t = (Thing *) func_0204688c(0x214, 3, 4);
                    if (t != 0) {
                        t = func_02014c30(t, 0x101);
                    }
                    if (v != t->pos) {
                        t->pos   = v;
                        t->dirty = 1;
                    }
                }
                func_02001914();
            }
            if (n <= 0) {
                return;
            }
        }
    }
}
}
