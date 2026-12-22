/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct XY {
    Fx32 x;
    Fx32 y;
};

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[8];
    u32 lo : 10;
    u32 mode : 2;
    u32 hi : 20;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
};

struct O {
    u8 pad[0x2ec];
    s16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x338 - 0x2ef];
    Spr *sub[5];
    Spr *spr;
    u8 pad350[0x384 - 0x350];
    Spr *f384;
};

extern "C" {
void *func_02046814(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049a88(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
extern u8 data_0212f7f0[];
extern u8 data_02117608[];
extern XY data_02139114[];

void func_02005fb4(O *o) {
    void *p;
    Spr *s;
    u8 i;

    if (o->sub[0] == NULL) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (o->sub[i] != NULL && o->sub[i]->y < data_02139114[0].y) {
            o->sub[i]->vx = -o->sub[i]->vy;
            o->sub[i]->vy = Fx32(0);
            o->sub[i]->y  = data_02139114[0].y;
        }
    }
    if (o->sub[0]->x < Fx32(0x7b000)) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (o->sub[i] != NULL) {
            if (o->sub[i] != NULL) {
                ((V *) o->sub[i])->f1();
            }
            o->sub[i] = 0;
        }
    }
    if (o->f384 != NULL) {
        if (o->f384 != NULL) {
            ((V *) o->f384)->f1();
        }
    }
    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->f384 = (Spr *) p;
    func_02049a88(o->f384, 4);
    func_02016708(o->f384, data_0212f7f0);
    o->f384->flags |= 0x10;
    o->f384->x = Fx32(0x7b000);
    o->f384->y = Fx32(0x41000);
    o->f2ee    = 1;
    p          = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->spr = (Spr *) p;
    func_02049a88(o->spr, 2);
    if (o->f2ec < 8) {
        func_02016708(o->spr, data_02117608 + o->f2ec * 8);
    } else {
        func_02016708(o->spr, data_02117608 + (o->f2ec - 9) * 8);
        o->spr->mode = 1;
    }
    func_020168a4(o->spr, 0);
    o->spr->x = Fx32(0x8f000);
    o->spr->y = Fx32(0x71000);
    s         = (Spr *) func_02046814(0x74, 0, 4);
    if (s != NULL) {
        s = func_020170c4(s, 0);
    }
    func_02049a88(s, 2);
    if (o->f2ec < 8) {
        func_02016708(s, data_02117608 + o->f2ec * 8);
    } else {
        func_02016708(s, data_02117608 + (o->f2ec - 1) * 8);
    }
    if (s != NULL) {
        ((V *) s)->f1();
    }
}
}
