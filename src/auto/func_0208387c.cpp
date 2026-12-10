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

struct Ent {
    Vec3 pos;
    u8 c;
    u8 d;
    u8 pad[2];
};

struct Grp {
    Ent ent[15];
    s32 count;
    s32 time;
    u8 valid;
};

struct Mgr {
    u8 pad[0x70];
    Grp grp[1];
};

struct Mgr2 {
    u8 pad[0x20ec];
    Thing *things[15];
};

struct G {
    u8 pad[0x480c];
    s32 now;
};

extern "C" {
extern G *data_0213e434;
extern s32 data_0213e580;
s32 func_0209b380(s32, s32);
s32 func_0204c928(s32);
void *func_0209b3e0(s32, s32, u8);
void func_0209b190(void *, Ent *);
void *func_0204688c(s32, s32, s32);
Thing *func_02014c30(void *, s32);
void func_020873e4(s32, Thing *);

void func_0208387c(Mgr *a, s32 idx) {
    Grp *g = &a->grp[idx];
    s32 n;
    s32 i;
    s32 k;
    Ent *e;
    if (g->valid == 0 || (s64) data_0213e434->now - g->time > 0xe10) {
        g->valid = 1;
        g->time  = data_0213e434->now;
        g->count = 0;
        n        = func_0209b380(data_0213e580, 0xf);
        for (i = 0; i < n; i++) {
            if (func_0204c928(0x43) != 0) {
                void *r = func_0209b3e0(data_0213e580, 0xf, i);
                e       = &g->ent[g->count];
                func_0209b190(r, e);
                e->d = 0;
                e->c = func_0204c928(0x32) != 0;
                g->count++;
            }
        }
    }
    for (i = 0; i < 15; i++) {
        ((Mgr2 *) a)->things[i] = 0;
    }
    for (k = 0; k < g->count; k++) {
        e = &g->ent[k];
        if (e->d == 0) {
            Thing *t = (Thing *) func_0204688c(0x214, 0, 4);
            if (t != 0) {
                t = func_02014c30(t, e->c ? 0x19 : 0x17);
            }
            ((Mgr2 *) a)->things[k] = t;
            t                       = ((Mgr2 *) a)->things[k];
            if (e->pos != t->pos) {
                t->pos   = e->pos;
                t->dirty = 1;
            }
            func_020873e4(data_0213e580, ((Mgr2 *) a)->things[k]);
        }
    }
}
}
