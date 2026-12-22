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
void func_020bb040(Cam *);
void func_020bb448(Cam *);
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
        func_020bb040(this);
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
extern World *data_0213e0a8;
extern Cam data_02139a94;
void func_02084494(void *, Actor *, s32);
void func_020872cc(World *, Actor *);
s32 *func_020c1130(void *);
s32 *func_020c1128(void *);
void func_02085e88(void *, const void *);
void func_020c10f8(void *, const void *);
void func_020b2814(void *, const void *, const void *);
void func_020c10a8(void *, const void *, const void *);
}

extern "C" void func_020c1134(CamMove *o) {
    if (o->state != 1) {
        return;
    }
    Actor *a = data_0213e0a8->player;
    func_02084494(data_0213e0a8->fc, a, 0);
    func_020872cc(data_0213e0a8, a);
    a->alpha = 0;
    a->flags |= 1;

    Vec3 oldPos;
    oldPos = data_02139a94.pos;
    Rot oldRot;
    const Rot &r0 = data_02139a94.rot;
    oldRot.x      = r0.x;
    oldRot.y      = r0.y;
    oldRot.z      = r0.z;
    Vec3 newPos(0, 0, 0);
    Rot newRot;
    newRot.x = Fx32(0);
    newRot.y = Fx32(0);
    newRot.z = Fx32(0);

    data_02139a94.SetState(o->mode);
    func_020bb448(&data_02139a94);
    newPos.x      = data_02139a94.pos.x;
    newPos.y      = data_02139a94.pos.y;
    newPos.z      = data_02139a94.pos.z;
    const Rot &r1 = data_02139a94.rot;
    newRot        = r1;

    data_02139a94.SetState(1);
    if (oldPos != data_02139a94.pos) {
        data_02139a94.pos   = oldPos;
        data_02139a94.dirty = 1;
    }
    data_02139a94.SetRot(oldRot);

    Vec3 toPos;
    Rot toRot;
    toRot.x = newRot.x;
    toRot.y = newRot.y;
    toRot.z = newRot.z;
    toPos   = newPos;
    s32 dPos[3];
    s32 dRot[3];
    func_02085e88(o->pos0, func_020c1130(&data_02139a94));
    func_020b2814(dPos, &toPos, o->pos0);
    func_02085e88(o->dpos, dPos);
    func_020c10f8(o->rot0, func_020c1128(&data_02139a94));
    func_020c10a8(dRot, &toRot, o->rot0);
    func_020c10f8(o->drot, dRot);
    o->f60   = 0;
    o->f64   = 0x10;
    o->state = 3;
}
