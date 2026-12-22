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
s32 func_0204cb3c(s32, s32);
s32 func_020734e4(u8 *, s32);
u32 func_02086038(Mgr *);
Thing *func_02087a98(Mgr *, u16);
void func_0201dc78(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018acc(void *);
void func_0208242c(Thing *, s32, s32);
void func_0208736c(Mgr *, Thing *);
extern u8 *data_0213e2f4;
extern s32 data_0212005c[];
extern Mgr *data_0213e440;
extern u8 data_0212008c[];
extern s32 data_027e1124;

void func_0207eac4(O *o) {
    Vec3 p;
    MsgA m;
    s16 n;
    u16 i;
    s32 id;
    Thing *t;
    s32 *k;
    if ((u8) func_0204cb3c(0, 1000) >= 20) {
        return;
    }
    i = func_0204cb3c(0, 0x38);
    n = 30;
    while (o->e[i].f10 != 0) {
        i = func_0204cb3c(0, 0x38);
        n--;
        if (n <= 0) {
            return;
        }
    }
    if (*(u32 *) (data_0213e2f4 + 0x4800) >= 0x17) {
        return;
    }
    if (o->cnt >= 5) {
        return;
    }
    o->cnt++;
    ((Ent *) ((s32) o + i * 0x2c))->f10 = 10;
    ((Ent *) ((u8 *) o + i * 0x2c))->f4 = data_0212005c[func_0204cb3c(0, 5)];
    k                                   = (s32 *) ((u8 *) &o->e[0].f4 + i * 0x2c);
    if (func_020734e4(data_0213e2f4 + 0x41f8, *k) == 0) {
        do {
            o->e[i].f4 = data_0212005c[func_0204cb3c(0, 5)];
        } while (func_020734e4(data_0213e2f4 + 0x41f8, o->e[i].f4) == 0);
    }
    id = data_0213e440->cur;
    if (id != *k) {
        return;
    }
    if (o->e[i].f24 != 0) {
        return;
    }
    if (func_02086038(data_0213e440) >= data_0212008c[id]) {
        return;
    }
    t = func_02087a98(data_0213e440, i);
    if (t != 0) {
        func_0201dc78(&m);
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
    func_0208242c(t, 0, 0);
    func_0208736c(data_0213e440, t);
}
}
