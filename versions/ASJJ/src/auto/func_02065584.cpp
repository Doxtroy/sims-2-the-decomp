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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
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
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 anim[0xc8];
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Spot {
    Vec3 pos;
};

struct World {
    u8 pad[0xf4];
    s32 id;
    Thing *player;
};

struct Game {
    u8 pad0[0x50];
    u8 f50;
    u8 pad51[0x245c - 0x51];
    s32 f2454;
    u8 pad2458[0x28cc - 0x2458];
    s32 f28cc;
    u8 pad28d0[0x47a8 - 0x28d0];
    s32 visitors;
    u8 pad47ac[0x4818 - 0x47ac];
    u32 flags;
};

struct Msg3 {
    u8 base[0x30];
    u16 f30;
    u8 f32;
    u8 f33;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 f37;
    u8 f38;
    u8 f39;
    u8 f3a;
};

struct Msg22 {
    u8 base[0x10];
    u16 f10[2];
    s32 f14[2];
    u16 f1c;
    u8 f1e;
    s32 f20;
};

struct Msg23 {
    u8 base[0x10];
    u8 f10;
    u16 f12;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
};

struct Msg46 {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 pad21[3];
};

struct Msg8 {
    u8 base[0x1c];
    u16 f1c;
    u8 pad1e[0x30 - 0x1e];
    u16 f30;
    u16 f32;
    u8 pad34[0x48 - 0x34];
};

extern "C" {
extern World *data_0213e0a8;
extern s32 data_02139a84;
s32 func_0209b190(World *, s32);
Spot *func_0209b1f0(World *, s32, u8);
void func_0209afa0(Spot *, Vec3 *);
Fx32 func_01ffc22c(const Vec3 &);
Thing *func_020879f8(World *, s32);
void func_0201d10c(void *);
void func_0201d554(void *);
void func_0201d82c(void *);
void func_020269fc(void *);
void func_0201dcd8(void *);
s32 func_020117e8(Thing *, s32, void *, s32);
void func_020117d8(Thing *, s32, void *, s32);
void func_02011090(Thing *, s32, s32, s32, u8);
void func_020b8aa4(void *);
void func_020b8e6c(void *);
void func_02018ac4(void *);
void func_020872cc(World *, Thing *);
void func_020d4b78(void);
void func_0204811c(s32, s32, s32, s32, s32, s32);

void func_02065584(Game *g) {
    g->visitors++;
    if (g->visitors < 3) {
        Spot *s0;
        Spot *s1;
        if (func_0209b190(data_0213e0a8, 6) <= 0) {
            return;
        }
        s0      = func_0209b1f0(data_0213e0a8, 6, 0);
        s1      = func_0209b1f0(data_0213e0a8, 6, 1);
        Vec3 d0 = data_0213e0a8->player->pos - s0->pos;
        Vec3 d1 = data_0213e0a8->player->pos - s1->pos;
        if (func_01ffc22c(d0) < func_01ffc22c(d1)) {
            s0 = s1;
        }
        Vec3 v;
        v.x.v = 0;
        v.y.v = 0;
        v.z.v = 0;
        for (u8 i = 0; i < 4; i++) {
            Msg3 m3;
            Msg22 m22;
            Msg23 m23;
            Msg46 m46;
            Msg8 m8;
            s32 act;
            Thing *t = func_020879f8(data_0213e0a8, i + 0x24);
            func_0209afa0(s0, &v);
            t->SetPos(v);
            func_020872cc(data_0213e0a8, t);
            func_0201d10c(&m3);
            func_0201d554(&m22);
            func_0201d82c(&m23);
            m3.f33 = 0;
            m3.f30 = 0x7d;
            m3.f37 = 1;
            m3.f39 = 1;
            func_020117e8(t, 3, &m3, 0);
            func_020117e8(t, 0x22, &m22, 0);
            m3.f30 = 0x7e;
            func_020117e8(t, 3, &m3, 0);
            m23.f12 = 0xc9;
            m23.f14 = 1;
            func_020117e8(t, 0x23, &m23, 0);
            m22.f10[0] = 0x11b;
            m22.f1c    = 0x7d;
            func_020117e8(t, 0x22, &m22, 0);
            func_020269fc(&m8);
            m8.f30 = 0x135;
            m8.f1c = i * 0x1e + 1;
            act    = func_020117e8(t, 8, &m8, 0);
            func_02011090(t, 0x7e, 0, 1, 1);
            func_020b8aa4(t->anim);
            func_020b8e6c(t->anim);
            func_0201dcd8(&m46);
            m46.f1c = m8.f1c;
            m46.f20 = 1;
            func_020117d8(t, 0x46, &m46, act);
            func_02018ac4(&m46);
            func_02018ac4(&m8);
            func_02018ac4(&m23);
            func_02018ac4(&m22);
            func_02018ac4(&m3);
        }
    } else {
        g->flags |= 0x8000;
        g->f2454 = 3;
        g->f28cc = 0xb;
        g->f50   = data_0213e0a8->id;
        func_020d4b78();
        func_0204811c(data_02139a84, 0x26, 0, 0x2e, 0x31, 1);
        func_0204811c(data_02139a84, 0x2e, 1, 0, 0, 0);
    }
}
}
