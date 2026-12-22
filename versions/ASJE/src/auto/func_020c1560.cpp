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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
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

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot &operator=(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Rot &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Cam;

extern "C" {
void func_020bb444(Cam *);
void func_020bb84c(Cam *);
}

struct Cam {
    Vec3 pos;
    Rot rot;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    u8 pad65[0x264 - 0x65];
    s32 state;
    s32 prev;

    void SetRot(const Rot &r) {
        if (!(r == rot)) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetState(s32 s) {
        prev  = state;
        state = s;
        func_020bb444(this);
    }
};

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x210 - 8];
    u8 alpha;
};

struct World {
    u8 pad0[0xf8];
    Actor *player;
    void *fc;
};

struct CamMove {
    u8 pad0[0x5c];
    s32 state;
    s32 f60;
    s32 f64;
    u8 pad68[0x6c - 0x68];
    s32 mode;
    s32 pos0[3];
    s32 dpos[3];
    s32 rot0[3];
    s32 drot[3];
};

extern "C" {
extern World *data_0213e440;
extern Cam data_02139e74;
void func_02084544(void *, Actor *, s32);
void func_0208736c(World *, Actor *);
s32 *func_020c155c(void *);
s32 *func_020c1554(void *);
void func_02085f28(void *, const void *);
void func_020c1524(void *, const void *);
void func_020b2904(void *, const void *, const void *);
void func_020c14d4(void *, const void *, const void *);
}

extern "C" void func_020c1560(CamMove *o) {
    if (o->state != 1) {
        return;
    }
    Actor *a = data_0213e440->player;
    func_02084544(data_0213e440->fc, a, 0);
    func_0208736c(data_0213e440, a);
    a->alpha = 0;
    a->flags |= 1;

    Vec3 oldPos;
    oldPos = data_02139e74.pos;
    Rot oldRot;
    const Rot &r0 = data_02139e74.rot;
    oldRot.x      = r0.x;
    oldRot.y      = r0.y;
    oldRot.z      = r0.z;
    Vec3 newPos(0, 0, 0);
    Rot newRot;
    newRot.x = Fx32(0);
    newRot.y = Fx32(0);
    newRot.z = Fx32(0);

    data_02139e74.SetState(o->mode);
    func_020bb84c(&data_02139e74);
    newPos.x      = data_02139e74.pos.x;
    newPos.y      = data_02139e74.pos.y;
    newPos.z      = data_02139e74.pos.z;
    const Rot &r1 = data_02139e74.rot;
    newRot        = r1;

    data_02139e74.SetState(1);
    if (oldPos != data_02139e74.pos) {
        data_02139e74.pos   = oldPos;
        data_02139e74.dirty = 1;
    }
    data_02139e74.SetRot(oldRot);

    Vec3 toPos;
    Rot toRot;
    toRot.x = newRot.x;
    toRot.y = newRot.y;
    toRot.z = newRot.z;
    toPos   = newPos;
    s32 dPos[3];
    s32 dRot[3];
    func_02085f28(o->pos0, func_020c155c(&data_02139e74));
    func_020b2904(dPos, &toPos, o->pos0);
    func_02085f28(o->dpos, dPos);
    func_020c1524(o->rot0, func_020c1554(&data_02139e74));
    func_020c14d4(dRot, &toRot, o->rot0);
    func_020c1524(o->drot, dRot);
    o->f60   = 0;
    o->f64   = 0x10;
    o->state = 3;
}
