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

struct Pt {
    u16 x;
    u16 y;
};

struct Ent {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
};

struct St {
    u8 pad[0x18];
    s32 mode;
    u8 pad1c[0xc4 - 0x1c];
    s32 fc4;
};

struct G {
    St *s;
    Ent e[3];
    u8 f10;
    u8 f11;
    u8 f12;
};

struct Spr {
    u8 pad[4];
    u32 flags;
    u8 pad8[8];
    Fx32 f10;
};

struct O {
    u8 pad[0x24];
    Spr **spr;
    u8 pad28[0x10];
    Spr *f38;
};

struct Touch {
    u8 flags;
    u8 pad[0x29];
    u16 x;
    u16 y;
};

extern "C" {
extern G *data_0213e234;
extern Touch *data_0213d43c;
extern u8 data_02125ac8[];
s32 func_0204f69c(Touch *, Pt, void *, s32, s32 *);
void func_020d54a8(s32);
void func_020b05c8(St *, s32);
void func_020b2ab4(O *);
void func_0203f690(Spr *, Fx32, s32);
void func_02049b14(Spr *, s32);

static inline void Touched(O *o) {
    s32 mode;
    s32 k;
    s32 sel;
    Pt p;
    Touch *tp;
    Ent *e;

    mode = data_0213e234->s->mode;
    if (mode == 2 || mode == 4) {
        tp = data_0213d43c;
        if ((((u32) (tp->flags << 27)) >> 31) != 0) {
            p.x = tp->x;
            p.y = tp->y;
            if (func_0204f69c(tp, p, data_02125ac8, 3, &sel) != 0) {
                k     = sel;
                e     = &data_0213e234->e[k];
                e->b3 = 1;
                e->b1 = 1;
                e->b0 = 0;
                o->spr[(u32) (k + 6)]->flags |= 1;
                if (k == data_0213e234->s->fc4) {
                    func_020d54a8(0x15e);
                } else {
                    func_020d54a8(0x15d);
                }
                func_020b05c8(data_0213e234->s, 1);
            }
        }
    }
}

void func_020b2d50(O *o) {
    s32 mode;
    s32 i;
    s32 k;
    Touch *tp;
    G *g;
    Ent *e;

    Touched(o);
    func_020b2ab4(o);
    g    = data_0213e234;
    mode = g->s->mode;
    if (g->f12 != mode) {
        if (mode == 4) {
            func_0203f690(o->f38, Fx32(0), 0);
            o->f38->f10 = Fx32(0x249);
            g           = data_0213e234;
            switch (g->f11) {
                case 0:
                    func_02049b14(o->spr[(u32) (g->s->fc4 + 3)], 4);
                    break;
                case 1:
                case 2:
                    for (i = 0; i < 3; i++) {
                        func_02049b14(o->spr[(u32) (i + 3)], 4);
                    }
                    break;
            }
        } else {
            o->f38->f10 = Fx32(0);
            for (i = 0; i < 3; i++) {
                func_02049b14(o->spr[(u32) (i + 3)], 2);
            }
        }
    }
    data_0213e234->f12 = data_0213e234->s->mode;
}
}
