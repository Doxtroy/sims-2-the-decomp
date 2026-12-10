/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5eb8(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    s32 Int() const {
        return v >> 12;
    }
};

typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

struct Obj {
    u8 pad[0x24];
    void *items[5];
    s32 idx;
    s32 state;
    s32 cur;
    s32 total;
};

extern "C" {
extern s32 data_027e0000;
extern u8 data_027e0014[];
extern BgCnt data_ov014_0214b2a8;
void func_020105d0(u8 *);
void func_0203d208(s32, BgCnt);
void func_ov014_0214a924(void *);

void func_ov014_0214acb4(Obj *o) {
    s32 eva = 16;
    s32 evb = 0;

    if (o->total != 0) {
        Fx32 t = Fx32(o->cur << 12) / Fx32(o->total << 12);
        eva    = (t * Fx32(0x10000)).Int();
        evb    = ((Fx32(0x1000) - t) * Fx32(0x10000)).Int();
    }
    switch (o->state) {
        case 0:
            break;
        case 2:
            if (o->cur == 0) {
                BgCnt c2 = data_ov014_0214b2a8;
                c2.scr += o->idx;
                func_ov014_0214a924(o->items[o->idx]);
                func_0203d208(1, c2);
            }
            if (o->cur == o->total) {
                o->state = 0;
                o->total = 0;
                o->cur   = 0;
            }
            break;
        case 1:
            if (o->cur == o->total) {
                func_020105d0(data_027e0014 + data_027e0000 * 0x34);
                o->state = 2;
                o->cur   = -1;
                o->total = 16;
            }
            evb ^= eva;
            eva ^= evb;
            evb ^= eva;
            break;
    }
    *(u16 *) 0x04001050 = 0xc52;
    *(u16 *) 0x04001052 = eva | (evb << 8);
    if (o->total != 0) {
        o->cur++;
    }
}
}
