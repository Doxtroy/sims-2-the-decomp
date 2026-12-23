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

struct Clock {
    u8 pad[0x10];
    s32 h;
    s32 m;
    s32 s;
};

struct Elem {
    u8 pad[0x54];
    s32 count;
};

struct Mgr {
    Elem elems[1];
};

struct Game {
    u8 pad[0x41f8];
    Mgr mgr;
    u8 pad2[0x47f0 - 0x41f8 - sizeof(Mgr)];
    Clock clock;
};

struct Ctx {
    u8 pad[0xf4];
    s32 id;
};

struct Room {
    s32 cur;
    u8 c[8];
    s32 t[7];
};

extern "C" {
extern Game *data_0213e2f4;
extern Ctx *data_0213e440;
s32 func_020f5b84(s32, s32);
s32 func_02073f14(s32);
s32 func_0207395c(Mgr *, s32, s32);
s32 func_0209b2b8(Ctx *, s32);
s32 func_0204cb3c(s32, s32);
void *func_0209b318(Ctx *, s32, u8);
void func_0209b0c8(void *, Vec3 *);
void *func_02046814(s32, s32, s32);
Thing *func_02014c30(void *, s32);
void func_0208736c(Ctx *, Thing *);

void func_02063744(Room *o, s32 id) {
    s32 cur;
    s32 d;
    s32 flag;
    s32 now;
    u8 i;
    s32 idx;
    s32 n;
    Elem *e;
    s32 h, m, s;
    Clock *c;
    u8 k;
    s32 last;
    u8 *p;
    s32 cnt;

    now = 0x80000000;
    c   = &data_0213e2f4->clock;
    h   = c->h;
    s   = c->s;
    m   = c->m;
    if (now < 0) {
        now -= func_020f5b84(now + 0x80000000, 86400);
    } else {
        now -= func_020f5b84(now, 86400);
    }
    now += s + (m * 60 + h * 3600);

    cur = -1;
    switch (id) {
        case 0x12:
            cur = 0;
            break;
        case 0xf:
            cur = 1;
            break;
        case 8:
            cur = 2;
            break;
        case 0x1d:
            cur = 3;
            break;
        case 0x14:
            cur = 4;
            break;
        case 10:
            cur = 5;
            break;
        case 6:
            cur = 6;
            break;
    }
    o->cur = cur;

    for (i = 0; i < 7; i++) {
        if (o->c[i] != 0 && i <= 5) {
            d    = now - o->t[i];
            flag = 0;
            if (d >= 600) {
                flag = 1;
                while (d >= 600) {
                    d -= 600;
                    if (o->c[i] != 0) {
                        o->c[i]--;
                        if (o->c[i] == 0) {
                            idx = func_02073f14(i);
                            if (idx != -1 && i != data_0213e440->id) {
                                e = &data_0213e2f4->mgr.elems[idx];
                                n = 5;
                                while (n--) {
                                    if (func_0207395c(&data_0213e2f4->mgr, idx, func_0204cb3c(0, e->count - 1))) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (flag) {
                Clock *c;
                s32 h, m, s;
                s32 v = o->t[i];
                c     = &data_0213e2f4->clock;
                s     = c->s;
                m     = c->m;
                h     = c->h;
                if (v < 0) {
                    o->t[i] -= func_020f5b84(v + 0x80000000, 86400);
                } else {
                    o->t[i] -= func_020f5b84(v, 86400);
                }
                o->t[i] += s + (m * 60 + h * 3600);
            }
        }
    }

    if (cur == -1) {
        return;
    }
    cnt = func_0209b2b8(data_0213e440, 2);
    if (cnt <= 0) {
        return;
    }
    k = 0;
    p = (u8 *) o + cur;
    if (k >= p[4]) {
        return;
    }
    last = cnt - 1;
    do {
        Vec3 v;
        Thing *t;
        void *q = func_0209b318(data_0213e440, 2, func_0204cb3c(0, last));
        v.x.v   = 0;
        v.y.v   = 0;
        v.z.v   = 0;
        func_0209b0c8(q, &v);
        t = (Thing *) func_02046814(0x214, 3, 4);
        if (t != 0) {
            t = func_02014c30(t, 0x104);
        }
        if (v != t->pos) {
            t->pos   = v;
            t->dirty = 1;
        }
        func_0208736c(data_0213e440, t);
        k++;
    } while (k < p[4]);
}
}
