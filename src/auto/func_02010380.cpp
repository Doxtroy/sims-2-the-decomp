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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool NonZero() const {
        return x != Fx32(0) || y != Fx32(0) || z != Fx32(0);
    }
};

struct Node {
    u8 pad0[4];
    Vec3 pos;
};

struct Obj {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 pad1[2];
    Vec3 vel;
    u8 pad2[0x24 - 0x1c];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    u8 pad3[0xdc - 0x84];
    u8 dirty;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

extern "C" {
extern s32 data_027e0000;
extern u8 data_0213927c[];
extern void *data_0213e580;
void func_020877e4(void *, Obj *);
Node *func_0200b8ac(void *);

void func_02010380(u32 n, Obj **objs) {
    u32 i;

    data_0213927c[data_027e0000] = 1;
    for (i = 0; i < n; i++) {
        Obj *o = objs[i];
        if (o->type == 1 || o->type == 2 || (o->type == 0xb && o->id == 0x11a) || (o->type == 0xb && o->id == 0x105)) {
            func_020877e4(data_0213e580, o);
        }
        if (o->vel.NonZero()) {
            Vec3 np = o->GetPos() + o->vel;
            o->SetPos(np);
            Node *p = func_0200b8ac(o->f24);
            if (p != 0) {
                p->pos += o->vel;
            }
            o->vel = Vec3(0, 0, 0);
        }
    }
    data_0213927c[data_027e0000] = 0;
}
}
