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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() :
        x(0),
        y(0) {}
    Fx32 LenSq() const {
        return x * x + y * y;
    }
};

struct Spr {
    virtual void f0();
    virtual void Release();
    volatile u32 flags;
    u8 pad8[0x10 - 0x8];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 pad10_10 : 22;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Layout {
    Spr **objs;
};

struct Touch {
    u8 b0 : 4;
    u8 press : 1;
    u8 release : 1;
    u8 b6 : 2;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
};

struct Sim {
    Spr *spr;
    s32 f4;
    Fx32 rot;
    s32 fc;
    u8 f10;
    u8 target;
    u8 x;
    u8 y;
    u8 dirty;
    u8 pad15[3];
};

struct Obj {
    u8 pad0[0x24];
    Layout *lay;
    u8 pad28[0x58 - 0x28];
    Sim s[8];
    u8 pad118[0xc9f4 - 0x118];
    u8 c9f4;
    u8 c9f5;
    u8 padc9f6[0xc9fd - 0xc9f6];
    u8 c9fd[2];
    u8 padc9ff;
    u8 ca00;
    u8 padca01[0xca0d - 0xca01];
    u8 ca0d;
};

struct Anims {
    u16 a[12];
};

extern "C" {
extern Touch *data_0213d81c;
extern u8 data_ov000_0214e84c[];
extern u8 data_ov000_0214e854[];
extern u8 data_ov000_0214e85c[];
extern u16 data_ov000_0214e864[];
s32 func_0204f5f0(Touch *, void *, s32, s32);
void func_02016688(Spr *, u16, s32);
void func_020154e4(Spr *, Fx32, Fx32, s32);
void func_02015578(Spr *, Fx32, Fx32, s16);
s32 func_020d5880(s32);
void func_020165bc(Spr *, s32);
void func_020168a4(Spr *, s32);
void func_020156b0(Spr *);
void func_ov000_0214a160(Obj *, s32, s32);
void func_02016708(Spr *, void *);

void func_ov000_0214c58c(Obj *o) {
    Touch *t = data_0213d81c;
    u16 x    = t->x;
    u16 y    = t->y;

    switch (o->c9f5) {
        case 6: {
            Sim *s = &o->s[o->ca0d];
            if (t->release) {
                if (func_0204f5f0(t, data_ov000_0214e85c, 1, 0) != 0) {
                    o->lay->objs[12]->flags &= ~0x400000;
                    func_02016688(o->lay->objs[12], data_ov000_0214e864[11], 0);
                    func_020154e4(s->spr, Fx32(0x800), Fx32(0x800), 5);
                    func_020d5880(0xe9);
                    o->c9f5 = 7;
                } else {
                    if (func_0204f5f0(data_0213d81c, data_ov000_0214e854, 1, 0) != 0) {
                        func_020165bc(o->lay->objs[3], 1);
                        o->c9fd[0] = 0x1e;
                        func_020d5880(0x171);
                    }
                    func_020168a4(s->spr, 2);
                    func_020156b0(s->spr);
                    o->lay->objs[12]->flags &= ~1;
                    func_ov000_0214a160(o, 9, 0);
                    o->ca0d = 8;
                    o->c9f5 = 0;
                }
            } else {
                s->spr->x           = Fx32(x << 12);
                s->spr->y           = Fx32(y << 12);
                o->lay->objs[12]->x = Fx32(x << 12);
                o->lay->objs[12]->y = Fx32(y << 12);
                if ((o->lay->objs[12]->flags & 0x400000) == 0x400000) {
                    o->lay->objs[12]->flags &= ~0x400000;
                    func_02016688(o->lay->objs[12], data_ov000_0214e864[9], 0);
                }
            }
            break;
        }
        case 7:
            if ((o->lay->objs[12]->flags & 0x400000) == 0x400000) {
                Sim *s = &o->s[o->ca0d];
                if (s->spr != 0) {
                    s->spr->Release();
                }
                s->spr = 0;
                o->lay->objs[12]->flags &= ~1;
                func_ov000_0214a160(o, 9, 0);
                o->ca0d = 8;
                o->c9f5 = 0;
            }
            break;
        case 0:
            if (t->press) {
                Sim *s = o->s;
                s32 fx = x << 12;
                s32 fy = y << 12;
                s32 i;
                for (i = 0; i < 8; i++, s++) {
                    if (s->spr != 0) {
                        Vec2 d;
                        d.x = Fx32(fx) - s->spr->x;
                        d.y = Fx32(fy) - s->spr->y;
                        if (d.LenSq() < Fx32(0x90000)) {
                            o->ca00 = 1;
                            o->ca0d = i;
                            func_02016708(s->spr, data_ov000_0214e84c);
                            func_020168a4(s->spr, 0);
                            s->dirty = 0;
                            func_02015578(s->spr, Fx32(0x1000), Fx32(0x1000), (s->rot * Fx32(0x28be)).v - 0x4000);
                            func_020154e4(s->spr, Fx32(0x1800), Fx32(0x1800), 5);
                            s->spr->mode = 3;
                            s->spr->x    = Fx32(fx);
                            s->spr->y    = Fx32(fy);
                            o->c9f5      = 6;
                            func_02016688(o->lay->objs[12], data_ov000_0214e864[10], 0);
                            o->lay->objs[12]->flags |= 0x11;
                            o->lay->objs[12]->x = Fx32(fx);
                            o->lay->objs[12]->y = Fx32(fy);
                            func_ov000_0214a160(o, 9, 2);
                            func_020d5880(0xe8);
                            break;
                        }
                    }
                }
            }
            break;
    }
}
}
