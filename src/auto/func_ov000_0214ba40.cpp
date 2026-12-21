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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Ent {
    u8 *spr;
    void *pal;
    u32 f8;
    u16 t;
    u8 state;
    u8 pad;
};

struct Obj {
    u8 pad[0x28];
    Ent ent[3];
    u8 pad2[0xc9f4 - 0x28 - 0x30];
    u8 c9f4;
    u8 pad3[10];
    u8 c9ff;
};

extern "C" {
void func_020165bc(u8 *, u8);
void func_0203f628(void *, Fx32, s32);

void func_ov000_0214ba40(Obj *o) {
    s32 i;
    if (o->c9f4 <= 2) {
        o->c9ff--;
    }
    for (i = 0; i < 3; i++) {
        if (o->ent[i].state != 5) {
            if (o->ent[i].t < 0xa00 && o->c9ff == 0) {
                o->ent[i].t++;
            }
            {
                Fx32 t = Fx32(o->ent[i].t << 12) / Fx32(0xa00000);
                func_020165bc(o->ent[i].spr, (t * Fx32(0x5000)).Int());
                func_0203f628(o->ent[i].pal, t, 0);
            }
        }
    }
    if (o->c9ff == 0) {
        o->c9ff = 3;
    }
}
}