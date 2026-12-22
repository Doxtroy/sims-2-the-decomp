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
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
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
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u16 f18;
    u8 p1a[0xa];
    s32 f24;
    s32 f28;
};

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct O {
    Ent e[0x39];
    u8 pad[0xd04 - 0x39 * 0x2c];
    u8 cnt;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
s32 func_0204cbb4(s32, s32);
s32 func_0207355c(u8 *, s32);
u32 func_020860b0(Mgr *);
Thing *func_02087b10(Mgr *, u16);
void func_0201dcf0(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018acc(void *);
void func_020824a4(Thing *, s32, s32);
void func_020873e4(Mgr *, Thing *);
extern u8 *data_0213e434;
extern s32 data_02120198[];
extern Mgr *data_0213e580;
extern u8 data_021201c8[];
extern s32 data_027e1124;

void func_0207eb3c(O *o) {
    Vec3 p;
    MsgA m;
    s16 n;
    u16 i;
    s32 id;
    Thing *t;
    s32 *k;
    if ((u8) func_0204cbb4(0, 1000) >= 20) {
        return;
    }
    i = func_0204cbb4(0, 0x38);
    n = 30;
    while (o->e[i].f10 != 0) {
        i = func_0204cbb4(0, 0x38);
        n--;
        if (n <= 0) {
            return;
        }
    }
    if (*(u32 *) (data_0213e434 + 0x4800) >= 0x17) {
        return;
    }
    if (o->cnt >= 5) {
        return;
    }
    o->cnt++;
    ((Ent *) ((s32) o + i * 0x2c))->f10 = 10;
    ((Ent *) ((u8 *) o + i * 0x2c))->f4 = data_02120198[func_0204cbb4(0, 5)];
    k                                   = (s32 *) ((u8 *) &o->e[0].f4 + i * 0x2c);
    if (func_0207355c(data_0213e434 + 0x41f8, *k) == 0) {
        do {
            o->e[i].f4 = data_02120198[func_0204cbb4(0, 5)];
        } while (func_0207355c(data_0213e434 + 0x41f8, o->e[i].f4) == 0);
    }
    id = data_0213e580->cur;
    if (id != *k) {
        return;
    }
    if (o->e[i].f24 != 0) {
        return;
    }
    if (func_020860b0(data_0213e580) >= data_021201c8[id]) {
        return;
    }
    t = func_02087b10(data_0213e580, i);
    if (t != 0) {
        func_0201dcf0(&m);
        m.f1c = 0x1e;
        m.f20 = 1;
        func_020117e8(t, 0x46, &m, 0);
        func_02011090(t, 0, 1, 1, 0);
        func_02018acc(&m);
    }
    p.x.v = data_027e1124;
    p.y.v = 0x199;
    p.z.v = data_027e1124;
    if (p != t->pos) {
        t->pos   = p;
        t->dirty = 1;
    }
    func_020824a4(t, 0, 0);
    func_020873e4(data_0213e580, t);
}
}
