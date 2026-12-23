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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Sprite {
    virtual void f0();
    virtual void Release();
    u32 flags;
    u8 pad8[0x10 - 0x8];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 blend : 2;
    u32 pad10_12 : 1;
    u32 color : 1;
    u32 pad10_14 : 18;
    u32 pad14_0 : 10;
    u32 prio : 2;
    u32 pal : 4;
    u32 pad14_16 : 16;
    u8 pad18[0x24 - 0x18];
    u16 f24;
    u8 pad26[0x50 - 0x26];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x72 - 0x58];
    u8 f72;
};

struct Item {
    Fx32 x;
    Fx32 y;
    u8 type;
};

struct Anim {
    u32 f0;
    u32 flags;
};

struct Obj {
    Fx32 x;
    Fx32 y;
    Fx32 angle;
    u8 padc[0x12 - 0xc];
    u8 f12;
    u8 pad13[0x1c - 0x13];
    Item *item;
    u8 pad20[0x28 - 0x20];
    Sprite *spr;
    u8 pad2c[0x38 - 0x2c];
    Anim *anim;
};

struct Pal {
    u8 b[8];
};

extern "C" {
void *func_02046814(s32, s32, s32);
Sprite *func_020170c4(void *, s32);
void func_02015578(Sprite *, Fx32, Fx32, s16);
void func_02016708(Sprite *, Pal *);
void func_020165bc(Sprite *, s32);
void *func_02016688(Anim *, s16, s32);
s32 func_020d5880(s32);
extern s16 data_0212b220[];
extern u8 *data_027e20d0;
extern Pal data_ov009_0214bf4c[];
extern Fx32 data_ov009_0214c0e0;
}

static inline Fx32 Scale(const Fx32 &a) {
    return Fx32((s32) (((s64) a.v * data_ov009_0214c0e0.v + 0x800) >> 12));
}
static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212b220[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212b220[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

/* Shows the sprite of the selected item, rotated with the view around (0x80, 0x4f) */
extern "C" void func_ov009_0214a818(Obj *o, Item *item) {
    Sprite *spr;

    if (o->item != item) {
        o->item = item;
        if (o->spr != 0) {
            if (o->spr != 0) {
                o->spr->Release();
            }
        }
        spr = (Sprite *) func_02046814(0x74, 0, 4);
        if (spr != 0) {
            spr = func_020170c4(spr, 8);
        }
        o->spr        = spr;
        spr->pal      = 5;
        spr->prio     = 3;
        o->spr->blend = 0;
        o->spr->color = 0;
    } else {
        spr = o->spr;
    }
    Fx32 dx = o->x - Scale(item->x);
    Fx32 dy = o->y - Scale(item->y);
    spr->x  = Fx32(0x80000) - dx * Cos(o->angle) + dy * Sin(o->angle);
    spr->y  = Fx32(0x4f000) - dy * Cos(o->angle) - dx * Sin(o->angle);
    func_02015578(spr, Fx32(0x1000), Fx32(0x1000), Idx(o->angle));
    spr->mode = 3;
    func_02016708(spr, &data_ov009_0214bf4c[item->type]);
    spr->f24 = 0xffff;
    if (o->f12 != 1) {
        spr->flags |= 1;
    } else {
        spr->flags &= ~1;
    }
    func_020165bc(spr, 0);
    data_027e20d0 = &spr->f72;
    if (o->f12 == 1) {
        o->f12 = 0;
        o->anim->flags &= ~0x10;
    }
    if (o->anim->flags & 0x10) {
        return;
    }
    func_02016688(o->anim, 0x1aba, 0);
    o->anim->flags |= 0x10;
    func_020d5880(0x14f);
}
