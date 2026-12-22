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
    u8 pad2[0xdc - 0x84];
    u8 dirty;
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

struct Slot {
    u8 pad[0x24];
    Thing *thing;
    u8 pad28[4];
};

struct O {
    Slot slots[57];
};

struct World {
    u8 pad[0xf4];
    s32 id;
    Thing *player;
};

struct G {
    u8 pad[0x47a8];
    s32 visitors;
};

struct Msg46 {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 pad21[3];
};

extern "C" {
extern World *data_0213e440;
extern G *data_0213e2f4;
s32 func_0209b2b8(World *, s32);
Spot *func_0209b318(World *, s32, u8);
void func_0209b0c8(Spot *, Vec3 *);
Fx32 func_01ffc22c(const Vec3 &);
Thing *func_02087a98(World *, u16);
void func_0201dc78(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018acc(void *);
void func_0208736c(World *, Thing *);

void func_02081b88(O *o) {
    if (data_0213e440->id == 0x13) {
        s32 n = data_0213e2f4->visitors;
        Thing *a;
        Thing *b;
        Thing *c;
        Thing *d;
        Spot *s0;
        Spot *s1;
        Thing *t;

        if (n <= 0) {
            return;
        }
        if (n >= 3) {
            return;
        }
        a = o->slots[36].thing;
        b = o->slots[37].thing;
        c = o->slots[38].thing;
        d = o->slots[39].thing;
        if (a != 0) {
            return;
        }
        if (b != 0) {
            return;
        }
        if (c != 0) {
            return;
        }
        if (d != 0) {
            return;
        }
        if (o->slots[40].thing != 0) {
            return;
        }
        if (func_0209b2b8(data_0213e440, 6) <= 0) {
            return;
        }
        s0      = func_0209b318(data_0213e440, 6, 0);
        s1      = func_0209b318(data_0213e440, 6, 1);
        Vec3 d0 = data_0213e440->player->pos - s0->pos;
        Vec3 d1 = data_0213e440->player->pos - s1->pos;
        if (func_01ffc22c(d0) < func_01ffc22c(d1)) {
            s0 = s1;
        }
        Vec3 v;
        v.x.v = 0;
        v.y.v = 0;
        v.z.v = 0;
        t     = func_02087a98(data_0213e440, 0x28);
        if (t != 0) {
            Msg46 m;
            func_0201dc78(&m);
            m.f1c = 0x1e;
            m.f20 = 1;
            func_020117e8(t, 0x46, &m, 0);
            func_02011090(t, 0, 1, 1, 0);
            func_02018acc(&m);
        }
        func_0209b0c8(s0, &v);
        t->SetPos(v);
        func_0208736c(data_0213e440, t);
    } else {
        data_0213e2f4->visitors = 0;
    }
}
}
