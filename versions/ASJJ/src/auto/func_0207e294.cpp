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

struct Slot {
    u8 p0[0xa3c];
    u16 f3c;
    u16 f3e;
    u8 f40;
    u8 f41;
    u8 p42[0xa];
};

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct O {
    Ent e[0x39];
    u8 pad[0xa00 - 0x39 * 0x2c];
    Slot slot[10];
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
s32 func_0204cbc0(s32, s32);
void func_0207e4f8(O *, s32);
u32 func_02085f98(Mgr *);
Thing *func_020879f8(Mgr *, u16);
void func_0201dcd8(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018ac4(void *);
void func_0208235c(Thing *, s32, s32);
void func_020872cc(Mgr *, Thing *);
extern Mgr *data_0213e0a8;
extern u8 data_0211fcf4[];
extern s32 data_027e1124;

void func_0207e294(O *o) {
    Vec3 p;
    MsgA m;
    s32 i;
    s32 found;
    u8 k;
    s32 id;
    Ent *e;
    Thing *t;

    if ((u16) func_0204cbc0(0, 1000) > 2) {
        return;
    }
    e = o->e;
    for (i = 0; i < 0x39; e++, i++) {
        if ((e->f10 == 3 || e->f10 == 5 || e->f10 == 10) && e->f24 == 0) {
            found = 0;
            for (k = 0; k < 10; k++) {
                Slot *s = (Slot *) ((u8 *) o + k * 0x4c);
                if (s->f41 != 0 && s->f40 != 0 && i == s->f3c) {
                    e->f4 = s->f3e;
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                func_0207e4f8(o, i);
                id = data_0213e0a8->cur;
                if (e->f4 == id) {
                    if (func_02085f98(data_0213e0a8) < data_0211fcf4[id]) {
                        if (e->f24 == 0) {
                            t = func_020879f8(data_0213e0a8, e->f18);
                            if (t != 0) {
                                func_0201dcd8(&m);
                                m.f1c = 0x1e;
                                m.f20 = 1;
                                func_020117e8(t, 0x46, &m, 0);
                                func_02011090(t, 0, 1, 1, 0);
                                func_02018ac4(&m);
                            }
                            p.x.v = data_027e1124;
                            p.y.v = 0x199;
                            p.z.v = data_027e1124;
                            if (p != t->pos) {
                                t->pos   = p;
                                t->dirty = 1;
                            }
                            func_0208235c(t, 0, -1);
                            func_020872cc(data_0213e0a8, t);
                        }
                    } else {
                        e->f8 = e->f4;
                    }
                }
            }
        }
    }
}
}
