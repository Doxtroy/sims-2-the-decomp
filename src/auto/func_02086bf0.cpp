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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator>>(s32 n) const {
        return Fx32(v >> n);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pad1[0x78 - 0xe];
    Vec3 pos;
    const Vec3 &Pos() const {
        return pos;
    }
};

struct Node {
    Ent *ent;
    Node *next;
};

struct List {
    u8 pad[0x34];
};

extern "C" {
extern s32 data_027e0000;
extern List data_027e0014[];
Node *func_0204561c(List *l);
Fx32 func_01ffc1ac(const Vec3 *v, s32 sh);

s32 func_02086bf0(void *self, Ent *target, Fx32 range) {
    Node *n;
    if (target == 0) {
        return 0;
    }
    range = range >> 1;
    for (n = func_0204561c(&data_027e0014[data_027e0000]); n != 0; n = n->next) {
        Ent *e;
        s32 ok;
        s32 ip;
        s32 f;
        u16 type;
        u16 id;
        u16 t;
        e    = n->ent;
        type = e->type;
        id   = e->id;
        ok   = 1;
        if (type != 2 && type != 13) {
            ip = 0;
            if (type == 11) {
                f = 1;
                t = id + 0xFF06;
                if (t <= 5) {
                    if ((1 << t) & 0x23) {
                        f = 0;
                    }
                }
                if (f != 0) {
                    ip = 1;
                }
            }
            if (ip == 0) {
                ok = 0;
            }
        }
        if ((ok != 0 || type == 1) && e != target && type == 11 &&
            ((id >= 0xd1 && id <= 0xe8) || (id >= 0xb9 && id <= 0xd0) || (id >= 0xe9 && id <= 0xf4) || id == 0x61 ||
             id == 0x65 || id == 0x60 || id == 0xb1)) {
            Vec3 d   = e->Pos() - target->Pos();
            Fx32 len = func_01ffc1ac(&d, 1);
            if (len < Fx32(0)) {
                len = len * Fx32(-0x1000);
            }
            if (len <= range) {
                return 1;
            }
        }
    }
    return 0;
}
}
