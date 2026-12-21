/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(Fx32 ax, Fx32 ay, Fx32 az) :
        x(ax),
        y(ay),
        z(az) {}
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Cam {
    Vec3 pos;
    Vec3 tgt;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void Move(const Vec3 &p) {
        SetPos(p);
    }
};

struct Self {
    u8 pad0[0x5c];
    Vec3 from;
    Vec3 to;
    u8 pad74[0x78 - 0x74];
    u16 mode;
    u16 timer;
    u8 pad7c[0x82 - 0x7c];
    u8 zoomed;
};

extern "C" {
extern Cam data_02139fb4;
}

extern "C" void func_ov003_02149cb8(Self *o) {
    Fx32 dt(0x14000);
    Fx32 dy = o->from.y - o->to.y;
    Fx32 dz = o->from.z - o->to.z;
    Fx32 sy = dy / dt;
    Fx32 sz = dz / dt;
    if (o->mode == 1) {
        sy *= Fx32(-0x1000);
        sz *= Fx32(-0x1000);
    }
    o->timer--;
    if (o->timer != 0) {
        Vec3 p(data_02139fb4.GetPos().x, data_02139fb4.GetPos().y + sy, data_02139fb4.GetPos().z + sz);
        data_02139fb4.Move(p);
        return;
    }
    if (o->mode == 1) {
        data_02139fb4.SetPos(o->to);
        o->zoomed = 1;
    } else {
        data_02139fb4.SetPos(o->from);
        o->zoomed = 0;
    }
    o->mode  = 0;
    o->timer = 0x14;
}
