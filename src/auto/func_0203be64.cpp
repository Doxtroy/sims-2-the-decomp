/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);
extern "C" void func_0203ba60(s32 i);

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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        Fx32 ny = y + b.y;
        Fx32 nx = x + b.x;
        return Vec2(nx.v, ny.v);
    }
    Vec2 &operator+=(const Vec2 &b) {
        *this = *this + b;
        return *this;
    }
};

struct Elem {
    u8 pad[0x14];
    volatile u32 flags;
    Vec2 a;
    Vec2 b;
    Vec2 vel;
    Vec2 tgt;
    u16 count;
    s16 rot;
    s16 rotSpd;
    s16 min;
    s16 max;
    s16 s42;
    s16 s44;
    u8 pad2[0x74 - 0x46];
};

struct Slot {
    u32 flags;
    u8 pad[4];
    Elem e[4];
};

extern "C" {
extern s32 data_027e0000;
extern Slot data_02139438[];
}

extern "C" void func_0203be64(void) {
    s32 i;

    if (data_02139438[data_027e0000].flags & 4) {
        return;
    }
    for (i = 0; i < 4; i++) {
        Elem *e = &data_02139438[data_027e0000].e[i];
        if (e->flags & 0x4f) {
            if (e->flags & 1) {
                if (e->count != 0) {
                    if (e->count == 1) {
                        e->b.x = e->tgt.x;
                        e->b.y = e->tgt.y;
                        e->flags &= ~1;
                    } else {
                        e->b.x += (e->tgt.x - e->b.x) / Fx32(e->count << 12);
                        e->b.y += (e->tgt.y - e->b.y) / Fx32(e->count << 12);
                    }
                    e->count--;
                } else {
                    e->b += e->vel;
                }
            }
            e->a.x = e->b.x;
            e->a.y = e->b.y;
            if (e->flags & 0x40) {
                func_0203ba60(i);
            }
            if (e->flags & 4) {
                e->rot += e->rotSpd;
                if (e->rotSpd > 0) {
                    if (e->rot >= e->max) {
                        e->rot = e->max;
                        if (e->min != e->max) {
                            e->rotSpd = -e->rotSpd;
                        }
                    }
                } else if (e->rotSpd < 0) {
                    if (e->rot <= e->min) {
                        e->rot = e->min;
                        if (e->min != e->max) {
                            e->rotSpd = -e->rotSpd;
                        }
                    }
                }
                e->flags |= 8;
            }
            if (e->flags & 2) {
                e->s42 += e->s44;
                e->flags |= 8;
            }
            if (e->flags & 8) {
                e->flags &= ~8;
            }
            e->flags |= 0x500;
        }
    }
}
