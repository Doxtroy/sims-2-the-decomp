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
    void Copy(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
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
    u8 pad3[3];
    u8 anim[4];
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

struct Spot {
    Vec3 pos;
};

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct O {
    Ent e[0x39];
    u8 pad[0xd06 - 0x39 * 0x2c];
    s16 guest;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
extern Mgr *data_0213e0a8;
extern u8 data_0211fcf4[];
extern s32 data_027e1124;

void func_0208052c(O *, s32);
s32 func_0209b190(Mgr *, s32);
Spot *func_0209b1f0(Mgr *, s32, u8);
void func_0209afa0(Spot *, Vec3 *);
s32 func_0204cbc0(s32, s32);
u32 func_02085f98(Mgr *);
Thing *func_020879f8(Mgr *, s32);
void func_0201dcd8(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018ac4(void *);
void func_01ffabc8(void *, s32, s32);
void func_0208235c(Thing *, s32, s32);
void func_020872cc(Mgr *, Thing *);

void func_020801b8(O *o, s32 room) {
    Vec3 v;
    Vec3 p;
    s32 i;
    Ent *e;

    func_0208052c(o, room);
    if (o->guest != 0x3f && room == 14) {
        s32 n = func_0209b190(data_0213e0a8, 7);
        if (n > 0) {
            Thing *t = func_020879f8(data_0213e0a8, o->guest);
            Spot *s;
            if (t != 0) {
                MsgA m;
                func_0201dcd8(&m);
                m.f1c = 0x1e;
                m.f20 = 1;
                func_020117e8(t, 0x46, &m, 0);
                func_02011090(t, 0, 1, 1, 0);
                func_02018ac4(&m);
            }
            s     = func_0209b1f0(data_0213e0a8, 7, func_0204cbc0(0, n - 1));
            v.x.v = 0;
            v.y.v = 0;
            v.z.v = 0;
            func_0209afa0(s, &v);
            if (v != t->pos) {
                t->pos   = v;
                t->dirty = 1;
            }
            func_01ffabc8(t->anim, 0x2f, 1);
            func_02011090(t, 0x75, 1, 1, 0);
        }
    }
    e = o->e;
    for (i = 0; i < 0x39; e++, i++) {
        if (e->f10 == 3 || e->f10 == 5 || e->f10 == 10 || e->f10 == 1 || e->f10 == 2) {
            if (i == 13 && e->f4 == 13) {
                e->f4 = 7;
            }
            if (room == e->f4) {
                if (func_02085f98(data_0213e0a8) >= data_0211fcf4[room]) {
                    return;
                }
                if (e->f24 == 0) {
                    Thing *t = func_020879f8(data_0213e0a8, e->f18);
                    if (t != 0) {
                        MsgA m;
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
                        t->pos.Copy(p);
                        t->dirty = 1;
                    }
                    func_0208235c(t, 1, -1);
                    func_020872cc(data_0213e0a8, t);
                }
            }
        }
    }
}
}
