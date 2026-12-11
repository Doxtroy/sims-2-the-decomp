/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
};

struct G1 {
    u8 pad[0xfc];
    u32 f;
};

struct G2 {
    u8 pad[0x78c];
    u16 cnt;
};

struct Obj {
    u8 p0[4];
    u32 flags;
    u8 p8[4];
    u16 state;
    u8 pe[0x78 - 0xe];
    Vec3 f78;
    Vec3 f84;
    Vec3 pos;
    u8 m9c[0x30];
    Vec3 fcc;
    u8 pd8[4];
    u8 dc;
    u8 pdd[0x14c - 0xdd];
    u8 f14c[0x20d - 0x14c];
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210;
};

extern "C" {
extern u8 data_027e1ec8;
extern G1 data_027e1e0c;
extern G2 *data_0213f98c;
extern void *data_0213e580;
extern u8 data_0213d754;

void func_020eeab0(s32, s32, s32, s32, s32, s32);
void func_02086064(void *, s32);
void func_0204b8a8(void *, void *);
void func_020bc86c(void *);
void func_020eeb70(void *);
void func_020eeb98(void *);
void func_020f5b94(void *, void *, s32, s32, s32);
void func_01ffba84(void *, void *);
void func_020f57b4(void *);
void func_020f57e0(void *, void *);
void func_020bd660(void *);

void func_020110d0(Obj *o) {
    Vec3 *q;
    Vec3 *w;
    u32 fl;
    G2 *g;
    u16 cnt;

    if ((o->flags & 1) != 1) {
        return;
    }
    if (o->f20d != 0 && o->f20f != 0) {
        return;
    }
    fl = 0;
    if (!(o->flags & 0x400)) {
        fl |= 0x8000;
    }
    cnt = data_0213f98c->cnt;
    func_020eeab0(0xf, 0, o->pos.x < Fx32(0) ? 1 : 2, cnt, o->f210, fl);
    g = data_0213f98c;
    g->cnt++;
    if (g->cnt > 0x3f) {
        g->cnt = 0;
    }
    if (o->flags & 0x10000) {
        func_02086064(data_0213e580, 2);
    } else if (o->state == 3) {
        func_02086064(data_0213e580, 1);
    } else {
        func_02086064(data_0213e580, 0);
        func_0204b8a8(&data_0213d754, o);
    }
    func_020bc86c(data_0213f98c);
    func_020eeb70(&o->pos);
    func_020eeb98(&o->f78);
    if (o->dc == 1) {
        o->dc = 0;
        func_020f57b4(o->m9c);
        q = &o->pos;
        func_020f5b94(o->m9c, o->m9c, q->x.v, q->y.v, q->z.v);
        func_01ffba84(o->m9c, &o->f84);
        w        = &o->f78;
        o->fcc.x = w->x;
        o->fcc.y = w->y;
        o->fcc.z = w->z;
    }
    func_020f57e0(o->m9c, &data_027e1ec8);
    data_027e1e0c.f = data_027e1e0c.f & ~0xa4;
    func_020bd660(o->f14c);
}
}
