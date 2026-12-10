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
};

struct Actor {
    u8 pad[0x78];
    Vec3 pos;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct MsgPos {
    u8 base[0x10];
    Vec3 pos;
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    s32 f1c;
    s32 f20;
    Fx32 a;
};

extern "C" {
void func_0201ca08(void *);
void func_0201d124(void *);
void func_02019cdc(void *);
void func_02019684(void *);
void func_0201dcf0(void *);
void func_020269b4(void *);
void func_020276c8(void *);
void func_020117e8(void *, s32, void *, void *);
s32 func_0200aac4(void *, s32);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018acc(void *);

void func_0201ea94(u8 *arg0, Actor *arg1, Actor *arg2) {
    u8 f[0x144];

    func_0201ca08(f + 0x0);
    func_0201d124(f + 0x34);
    func_02019cdc(f + 0x70);
    func_02019684(f + 0xa0);
    func_0201dcf0(f + 0xb8);
    func_020269b4(f + 0xf8);
    func_020276c8(f + 0xdc);
    *(s32 *) (f + 0xd4) = 0x3c;
    *(u8 *) (f + 0xd8)  = 1;
    func_020117e8(arg2, 0x46, f + 0xb8, 0);
    *(u16 *) (f + 0x114) = 0x5a;
    func_020117e8(arg2, 9, f + 0xf8, 0);
    *(u16 *) (f + 0x114) = 0;
    func_020117e8(arg2, 8, f + 0xf8, 0);
    *(Actor **) (f + 0xb0) = arg1;
    func_020117e8(arg1, 0x1e, f + 0xa0, 0);
    *(u8 *) (f + 0xd8) = 0;
    func_020117e8(arg1, 0x46, f + 0xb8, 0);
    *(u16 *) (f + 0x114) = 0x5a;
    func_020117e8(arg1, 9, f + 0xf8, 0);
    *(u16 *) (f + 0x114) = 0;
    func_020117e8(arg1, 8, f + 0xf8, 0);
    *(u16 *) (f + 0x64) = 0x55;
    func_020117e8(*(void **) (arg0 + 0x4), 3, f + 0x34, arg0);
    *(Actor **) (f + 0xec) = arg1;
    *(u16 *) (f + 0xf0)    = 2;
    func_020117e8(*(void **) (arg0 + 0x4), 0x21, f + 0xdc, arg0);
    *(Actor **) (f + 0xec) = arg2;
    func_020117e8(*(void **) (arg0 + 0x4), 0x21, f + 0xdc, arg0);
    ((MsgPos *) (f + 0x70))->pos = (*(Actor **) (arg0 + 0x44))->GetPos();
    func_020117e8(*(void **) (arg0 + 0x4), 0x10, f + 0x70, arg0);
    ((Msg1b *) (f + 0x0))->pos = arg1->GetPos();
    ((Msg1b *) (f + 0x0))->a   = Fx32(0xf000);
    func_020117e8(*(void **) (arg0 + 0x4), 0x1b, f + 0x0, arg0);
    func_02011090(*(void **) (arg0 + 0x4), func_0200aac4(*(void **) (arg0 + 0x4), 0), 0, 1, 0);
    func_02018acc(f + 0xdc);
    func_02018acc(f + 0xf8);
    func_02018acc(f + 0xb8);
    func_02018acc(f + 0xa0);
    func_02018acc(f + 0x70);
    func_02018acc(f + 0x34);
    func_02018acc(f + 0x0);
}
}
