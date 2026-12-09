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
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Spr {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
};

struct Ent {
    s32 used;
    Spr *spr;
    s32 x;
    s32 y;
    u8 flag;
};

struct Self {
    u8 pad[0x2d4];
    Fx32 dx;
    Fx32 dy;
    s32 sel;
};

extern "C" {
extern u8 *data_0213d95c;
void func_02008458(Self *self, s32 sel, s32 on, Ent *tbl);
s32 func_020d59bc(s32 se);

void func_020062a8(Self *self, u16 *px, u16 *py, u16 *qx, u16 *qy, Ent *tbl) {
    u8 i;

    *px = *(u16 *) (data_0213d95c + 0x2a);
    *py = *(u16 *) (data_0213d95c + 0x2c);
    *qx = *px;
    *qy = *py;
    for (i = 0; i < 10; i++) {
        if (tbl[i].used != 0) {
            Spr *s = tbl[i].spr;
            if (Fx32(*px << 12) >= s->x && Fx32(*py << 12) >= s->y && Fx32(*px << 12) <= s->x + Fx32(0x28000) &&
                Fx32(*py << 12) <= s->y + Fx32(0x30000)) {
                self->sel = i;
                func_02008458(self, self->sel, 1, tbl);
                func_020d59bc(0x124);
            }
        }
    }
    if (self->sel != -1) {
        self->dx = Fx32(*px << 12) - tbl[self->sel].spr->x;
        self->dy = Fx32(*py << 12) - tbl[self->sel].spr->y;
    }
}
}
