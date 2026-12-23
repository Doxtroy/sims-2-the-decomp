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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Spr {
    virtual void f0();
    virtual void Release();
    u8 pad4[0x10 - 0x4];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 pad10_10 : 22;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Ent {
    Spr *obj;
    Fx32 angle;
    Fx32 radius;
    Fx32 speed;
    Fx32 f10;
    Fx32 scale;
    u8 used;
    u8 held;
    u16 id;
};

struct Obj {
    u8 pad0[0x24];
    u8 touch;
    u8 pad25;
    u16 sel;
    Ent ent[10];
};

extern "C" {
extern s16 data_0212b360[];
s32 func_020d59bc(s32);
void func_020168a4(Spr *, s32);
void func_02015578(Spr *, Fx32, Fx32, u16);
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212b360[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b360[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

static inline void Release(Obj *o, u8 i) {
    if (o->ent[i].used != 0) {
        o->ent[i].used = 0;
        if (o->ent[i].obj != 0) {
            if (o->ent[i].obj != 0) {
                o->ent[i].obj->Release();
            }
        }
        o->ent[i].obj = 0;
    }
}

/* Moves the entries on their orbit around (0x80, 0x53); a touch on one of them picks it up */
extern "C" void func_ov017_0214a354(Obj *o, u16 x, u16 y) {
    Fx32 fx = Fx32(x << 12);
    Fx32 fy = Fx32(y << 12);
    u8 i;

    for (i = 0; i < 10; i++) {
        if (!o->ent[i].used) {
            continue;
        }
        if (o->touch && o->sel == 10 && fx >= o->ent[i].obj->x - o->ent[i].scale * Fx32(0x14000) &&
            fx <= o->ent[i].obj->x + o->ent[i].scale * Fx32(0x14000) &&
            fy >= o->ent[i].obj->y - o->ent[i].scale * Fx32(0x14000) &&
            fy <= o->ent[i].obj->y + o->ent[i].scale * Fx32(0x14000)) {
            func_020d59bc(0x16e);
            o->ent[i].held = 1;
            o->sel         = i;
            func_020168a4(o->ent[o->sel].obj, 0);
        }
        if (!o->ent[i].held) {
            o->ent[i].angle += o->ent[i].speed;
            o->ent[i].scale = o->ent[i].radius / Fx32(0x3c000) + Fx32(0x199);
            o->ent[i].speed += Fx32(0xcc);
            o->ent[i].radius -= o->ent[i].f10;
            o->ent[i].obj->x = Cos(o->ent[i].angle * Fx32(0x47)) * o->ent[i].radius + Fx32(0x80000);
            o->ent[i].obj->y = Sin(o->ent[i].angle * Fx32(0x47)) * o->ent[i].radius + Fx32(0x53000);
            func_02015578(o->ent[i].obj, o->ent[i].scale, o->ent[i].scale, 0);
            o->ent[i].obj->mode = 3;
        }
        if (o->ent[i].scale > Fx32(0x199) && o->ent[i].radius > Fx32(0x3000)) {
            continue;
        }
        Release(o, i);
    }
}
