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
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Rot3 {
    Fx32 x, y, z;
    Rot3() {}
    Rot3 &operator=(const Rot3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Rot3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct V3 {
    s32 x, y, z;
};

struct Camera {
    V3 pos;
    Rot3 tgt;
    Vec3 scale;
    u8 m[0x30];
    V3 v54;
    u8 pad60[4];
    u8 dirty;
    void SetTgt(const Rot3 &p) {
        if (!(p == tgt)) {
            tgt   = p;
            dirty = 1;
        }
    }
};

struct Thing {
    u8 pad[0x78];
    Rot3 pos;
};

struct G {
    u8 pad0[0xC];
    s32 f0c;
    u8 pad10[0x61C - 0x10];
    Rot3 v61c;
    Vec3 v628;
};

struct Flags {
    u8 pad[0xB];
    volatile u8 f0b;
};

extern "C" {
extern Flags data_021424f8;
extern u8 *data_0213e580;
extern G data_02142848;
extern u8 data_02139fc0[];
void func_02015394(void *);
void func_02015360(void *);
void func_02015354(void *, s32);
void func_02015338(void *, void *, void *, void *);
void func_02015334(void *);
void func_020f57b4(void *);
void func_020f5b94(void *, void *, s32, s32, s32);
void func_01ffba84(void *, void *);
void func_01ffb98c(void *, void *, void *);
void func_020d4cac(void);
void func_020d8cb4(void);
void func_020d8a70(void);
}

extern "C" {

void func_020d6048(void) {
    Thing *t;

    if (data_021424f8.f0b & 8) {
        return;
    }
    data_021424f8.f0b |= 0x80;
    t = *(Thing **) (data_0213e580 + 0xF8);
    if (t != 0) {
        const Rot3 &p      = t->pos;
        data_02142848.v61c = p;
    }
    Camera cam;
    Fx32 c[3];
    func_02015394(&cam.pos);
    func_02015360(&cam.tgt);
    func_02015354(&c[2], 1);
    func_02015354(&c[1], 1);
    func_02015354(&c[0], 1);
    func_02015338(&cam.scale, &c[0], &c[1], &c[2]);
    func_02015334(cam.m);
    cam.dirty     = 1;
    const Rot3 &q = *(const Rot3 *) data_02139fc0;
    cam.SetTgt(q);
    Vec3 r;
    Vec3 up(0x1000, 0, 0);
    if (cam.dirty == 1) {
        cam.dirty = 0;
        func_020f57b4(cam.m);
        const Vec3 &s = cam.scale;
        func_020f5b94(cam.m, cam.m, s.x.v, s.y.v, s.z.v);
        func_01ffba84(cam.m, &cam.tgt);
        cam.v54 = cam.pos;
    }
    func_01ffb98c(&r, cam.m, &up);
    data_02142848.v628 = r;
    func_020d4cac();
    func_020d8cb4();
    if (!(data_021424f8.f0b & 0x80)) {
        return;
    }
    if ((data_021424f8.f0b & 0x40) && !(data_02142848.f0c & 0xC)) {
        func_020d8a70();
    }
    data_021424f8.f0b &= ~0xC0;
}
}
