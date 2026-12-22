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
    u8 pad[0x78];
    Grp grp[1];
};

struct Mgr2 {
    u8 pad[0x20f4];
    Thing *things[15];
};

struct G {
    u8 pad[0x4814];
    s32 now;
};

extern "C" {
extern G *data_0213df5c;
extern s32 data_0213e0a8;
s32 func_0209b190(s32, s32);
s32 func_0204c934(s32);
void *func_0209b1f0(s32, s32, u8);
void func_0209afa0(void *, Ent *);
void *func_020468a0(s32, s32, s32);
Thing *func_02014c28(void *, s32);
void func_020872cc(s32, Thing *);

void func_02083744(Mgr *a, s32 idx) {
    Grp *g = &a->grp[idx];
    s32 n;
    s32 i;
    s32 k;
    Ent *e;
    if (g->valid == 0 || (s64) data_0213df5c->now - g->time > 0xe10) {
        g->valid = 1;
        g->time  = data_0213df5c->now;
        g->count = 0;
        n        = func_0209b190(data_0213e0a8, 0xf);
        for (i = 0; i < n; i++) {
            if (func_0204c934(0x43) != 0) {
                void *r = func_0209b1f0(data_0213e0a8, 0xf, i);
                e       = &g->ent[g->count];
                func_0209afa0(r, e);
                e->d = 0;
                e->c = func_0204c934(0x32) != 0;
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
            Thing *t = (Thing *) func_020468a0(0x214, 0, 4);
            if (t != 0) {
                t = func_02014c28(t, e->c ? 0x19 : 0x17);
            }
            ((Mgr2 *) a)->things[k] = t;
            t                       = ((Mgr2 *) a)->things[k];
            if (e->pos != t->pos) {
                t->pos   = e->pos;
                t->dirty = 1;
            }
            func_020872cc(data_0213e0a8, ((Mgr2 *) a)->things[k]);
        }
    }
}
}
