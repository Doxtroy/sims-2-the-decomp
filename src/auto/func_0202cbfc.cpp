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

struct MsgD {
    u8 base[0x10];
    Vec3 pos;
    Fx32 scale;
};

extern "C" {
void func_02026be8(void *);
void func_0201d124(void *);
void func_020276c8(void *);
void func_0201a49c(void *);
void func_0201d56c(void *);
void func_0201d844(void *);
void func_020269b4(void *);
void func_020b9338(void *);
void func_020b9154(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02018acc(void *);

s32 func_0202cbfc(u8 *arg0, u8 *arg1) {
    u8 f[0x128];

    func_02026be8(f + 0x0);
    func_0201d124(f + 0x1c);
    func_020276c8(f + 0x58);
    func_0201a49c(f + 0x74);
    func_0201d56c(f + 0xa0);
    func_0201d844(f + 0xc4);
    func_020269b4(f + 0xdc);
    func_020b9338(arg1 + 0x14c);
    func_020b9154(arg1 + 0x14c);
    *(s32 *) (f + 0xb4) = 0;
    func_020117e8(arg1, 0x22, f + 0xa0, arg0);
    *(s32 *) (f + 0x68) = *(s32 *) (arg0 + 4);
    *(u16 *) (f + 0x6c) = 0x20;
    *(u8 **) (f + 0x70) = arg1;
    func_020117e8(arg1, 0x21, f + 0x58, arg0);
    *(u16 *) (f + 0x10c) = 0x2c;
    *(u16 *) (f + 0xf8)  = 0;
    *(s32 *) (f + 0x108) = 0;
    func_020117e8(arg1, 8, f + 0xdc, arg0);
    *(s32 *) (f + 0x68) = *(s32 *) (arg0 + 4);
    *(u16 *) (f + 0x6c) = 0x36;
    *(u8 **) (f + 0x70) = arg1;
    func_020117e8(arg1, 0x21, f + 0x58, arg0);
    *(u16 *) (f + 0x4c) = 0x50;
    *(u8 *) (f + 0x4f)  = 0;
    func_020117e8(arg1, 3, f + 0x1c, arg0);
    *(s32 *) (f + 0xb4) = *(s32 *) (arg0 + 4);
    func_020117e8(arg1, 0x22, f + 0xa0, arg0);
    ((MsgD *) (f + 0x74))->scale = Fx32(0x1000);
    ((MsgD *) (f + 0x74))->pos   = (*(Actor **) (arg0 + 4))->GetPos();
    func_020117e8(arg1, 6, f + 0x74, arg0);
    func_02018acc(f + 0xdc);
    func_02018acc(f + 0xc4);
    func_02018acc(f + 0xa0);
    func_02018acc(f + 0x74);
    func_02018acc(f + 0x58);
    func_02018acc(f + 0x1c);
    func_02018acc(f + 0x0);
    return 0;
}
}
