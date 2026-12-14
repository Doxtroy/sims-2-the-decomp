/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void func_02001944(s32);
s32 func_020f5eb8(s32, s32);
void func_02001914(void);
void func_02084874(void *, u8);
void func_0203c2c4(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct V {
    virtual void f0();
};

struct Mgr {
    u8 pad[0xfc];
    void *fc;
};

struct Fade {
    u8 pad0[0x8];
    s32 state;
    u8 padc[0x10 - 0xc];
    s32 mode;
    u8 pad14[0x18 - 0x14];
    u8 b18;
    u8 pad19[0x1c - 0x19];
    s32 cnt;
    s32 dur;
    Fx32 t;
    V *obj;
    void (*cb)(void);
    s32 f30;
    u8 pad34[0x544 - 0x34];
    s32 h;
    s32 y;
    s32 z;
};

extern "C" {
void func_020572c8(Fade *);
extern Mgr *data_0213e580;
}

extern "C" void func_0205844c(Fade *o) {
    if (o->state < 1) {
        return;
    }
    if (o->state == 4) {
        return;
    }
    func_02001944(1);
    if (o->dur != 0) {
        if (o->state != 3 || o->f30 == 0) {
            o->cnt++;
        }
        o->t = Fx32(o->cnt << 12) / Fx32(o->dur << 12);
    }
    switch (o->state) {
        case 0:
            break;
        case 1: {
            s32 h = o->h;
            o->y  = h + (((Fx32(0x1000) - o->t) * Fx32((0xc0 - h) << 12)).v >> 12);
            o->z  = (o->t * Fx32(0x8000)).v >> 12;
            if (o->cnt >= o->dur) {
                o->state = 2;
                o->cnt   = 0;
                o->dur   = 0;
            }
            break;
        }
        case 2:
            o->y = o->h;
            o->z = 8;
            if (o->obj != 0) {
                o->obj->f0();
                o->obj = 0;
            }
            if (o->cb != 0) {
                o->cb();
                o->cb = 0;
            }
            break;
        case 3: {
            s32 h = o->h;
            o->y  = h + ((o->t * Fx32((0xc0 - h) << 12)).v >> 12);
            o->z  = ((Fx32(0x1000) - o->t) * Fx32(0x8000)).v >> 12;
            if (o->cnt >= o->dur) {
                o->state = 4;
                o->cnt   = 0;
                o->dur   = 0;
                func_02001914();
                return;
            }
            break;
        }
        case 4:
            break;
        case 5: {
            u8 b     = o->b18;
            o->state = 0;
            o->b18   = 0;
            func_02001914();
            func_02084874(data_0213e580->fc, b);
            return;
        }
    }
    if (o->state == 2 && o->mode != 3) {
        func_020572c8(o);
    }
    func_0203c2c4(0, -o->y << 16);
    func_02001914();
}
