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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 ToInt() const {
        return (v + 0x800) >> 12;
    }
};

struct BgCnt {
    u16 pri : 2;
    u16 charBase : 3;
    u16 rest : 11;
};

struct Obj {
    u8 pad0[0xc0];
    BgCnt bg[2];
    u8 pad1[0xe4 - 0xc4];
    u8 xe4;
    u8 pad2[3];
    Fx32 angle;
    Fx32 speed;
    u8 pad3[0x100 - 0xf0];
    s32 delay;
    Fx32 accel;
    u8 active;
    u8 dirty;
};

extern "C" {
extern s32 data_027e0000;
void func_02066cac(Obj *);
s32 func_02043d38(s32, u32 *);
}

extern "C" void func_0206719c(Obj *o) {
    u32 dst;
    BgCnt *bg;
    s32 k;
    u16 idx;

    if (!o->active) {
        return;
    }
    o->dirty = 1;
    func_02066cac(o);
    if (o->xe4 == 0) {
        bg = &o->bg[1];
        k  = 0x79;
    } else {
        bg = &o->bg[0];
        k  = 1;
    }
    if (o->delay == 0) {
        if (o->accel < Fx32(8)) {
            o->accel += Fx32(1);
            if (o->accel > Fx32(8)) {
                o->accel = Fx32(8);
            }
        }
        if (o->speed < Fx32(0x80)) {
            o->speed += o->accel;
            if (o->speed > Fx32(0x80)) {
                o->speed = Fx32(0x80);
            }
        } else if (o->speed > Fx32(0x80)) {
            o->speed -= o->accel;
            if (o->speed < Fx32(0x80)) {
                o->speed = Fx32(0x80);
            }
        }
    } else {
        o->delay--;
    }
    o->angle += o->speed;
    o->angle.v &= 0xfff;
    idx = (u16) (0x1a3a + (o->angle * Fx32(0x1f000)).ToInt());
    dst = (data_027e0000 << 21) + 0x6000000 + (bg->charBase << 14) + k * 64;
    func_02043d38(idx, &dst);
}
