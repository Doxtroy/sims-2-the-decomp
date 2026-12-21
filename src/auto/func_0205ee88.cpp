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

struct Spot {
    Fx32 x, y;
};

struct G {
    u8 pad[0x41f8];
    u8 f41f8[0x480c - 0x41f8];
    s32 now;
};

struct Room {
    s32 cur;
    s32 prev;
    u8 c[0x24];
    s32 t[0x21];
    s32 last;
};

extern "C" {
extern G *data_0213e434;
extern s32 data_0213e580;
extern u8 data_02131f34[];
s32 func_0207355c(void *, s32);
s32 func_0209b380(s32, s32);
s32 func_0204cbb4(s32, s32);
Spot *func_0209b3e0(s32, s32, u8);
void func_0209b190(void *, Vec3 *);
void *func_0204688c(s32, s32, s32);
Thing *func_02014c30(void *, s32);
void func_020873e4(s32, Thing *);

static inline s32 Abs(s32 v) {
    if (v < 0) {
        s32 m = -1;
        v     = v * m;
    }
    return v;
}

void func_0205ee88(Room *o, s32 id) {
    s32 best;
    s32 idx;
    s32 now;
    s32 n;
    s32 dd;
    u8 i;
    u8 k;

    o->prev = o->cur;
    o->cur  = id;
    now     = data_0213e434->now;
    if (Abs((s32) ((s64) o->last - now)) >= 300) {
        best = 0;
        idx  = 0;
        for (i = 0; i < 0x21; i++) {
            if (data_02131f34[i] != 0 && i != o->prev) {
                dd = Abs(now - o->t[i]);
                if (dd > best) {
                    best = dd;
                    idx  = i;
                }
            }
        }
        if (data_02131f34[idx] != 0 && func_0207355c(data_0213e434->f41f8, idx) != 0) {
            o->c[idx]++;
            if (o->c[idx] > 9) {
                o->c[idx] = 9;
            }
        }
        o->t[idx] = now;
        o->last   = now;
    }
    n = func_0209b380(data_0213e580, 1);
    if (n <= 0) {
        return;
    }
    for (k = 0; k < o->c[o->cur]; k++) {
        Vec3 v;
        Thing *t;
        Spot *q = func_0209b3e0(data_0213e580, 1, func_0204cbb4(0, n - 1));
        v.x.v   = 0;
        v.y.v   = 0;
        v.z.v   = 0;
        func_0209b190(q, &v);
        v.y = q->y;
        t   = (Thing *) func_0204688c(0x214, 3, 4);
        if (t != 0) {
            t = func_02014c30(t, 0x100);
        }
        if (v != t->pos) {
            t->pos   = v;
            t->dirty = 1;
        }
        func_020873e4(data_0213e580, t);
    }
}
}
