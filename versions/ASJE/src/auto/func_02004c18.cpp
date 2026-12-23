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
    void *type;
    Spr *spr;
    Fx32 x;
    Fx32 y;
    u8 flag;
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 trig : 1;
    u8 b3 : 1;
    u8 on : 1;
    u8 off : 1;
    u8 b6 : 2;
    u8 pad1[0x29];
    u16 x;
    u16 y;
};

struct Self {
    u8 pad[0x2d4];
    Fx32 dx;
    Fx32 dy;
    s32 sel;
    s32 f2e0;
    u8 pad2e4[0x2f0 - 0x2e4];
    u8 f2f0;
    u8 f2f1;
    u8 f2f2;
    u8 f2f3;
    u8 f2f4;
    u8 pad2f5[0x306 - 0x2f5];
    u8 f306;
    u8 f307;
    u8 s308[0x18];
    u8 s320[0x18];
};

extern "C" {
extern u8 *data_0213e2f4;
extern Touch *data_0213d81c;
extern u16 data_02139104;
extern u16 data_021390f8;
void func_02050a78(u8 *, s32);
void func_0200367c(Self *, s32);
void func_020168a4(Spr *, s32);
s32 func_02007a50(Self *self, s32 x, s32 y, Ent *tbl, s32 sel);
void func_020081f0(Self *, Ent *, s32, s32, s32);
s32 func_020d5880(s32 se);

static inline void Finish(Self *self) {
    self->sel  = -1;
    self->f2e0 = -1;
    self->f2f0 = 6;
    if (self->f2f4 != 0) {
        return;
    }
    if (self->f2f1 == 1) {
        func_02050a78(self->s308, 0);
    } else {
        func_02050a78(self->s320, 0);
    }
    func_0200367c(self, 0x69f);
}

static inline s32 Drop(Self *self, u16 x, u16 y, Ent *tbl, s32 sel) {
    s32 ret = 0;
    if (sel != -1) {
        if (x >= 0xd0 && x <= 0xf8 && y >= 5 && y <= 0x35) {
            func_020081f0(self, tbl, sel & 0xff, 0, 1);
            ret = 1;
            func_020d5880(0x124);
        }
    }
    return ret;
}

void func_02004c18(Self *self, Ent *tbl) {
    s32 found = 0;
    u8 k;
    u32 i;

    for (k = 0; k < 10; k++) {
        if (tbl[k].type != 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        if (self->f2f4 != 0) {
            (*(u8 **) (data_0213e2f4 + 0x479c))[0x426] = 3;
            (*(s8 **) (data_0213e2f4 + 0x479c))[0x42c] = -1;
        }
        Finish(self);
        return;
    }
    if (data_0213d81c->on && self->f306 == 0) {
        data_02139104 = data_0213d81c->x;
        data_021390f8 = data_0213d81c->y;
        for (i = 0; i < 10; i++) {
            if (tbl[i].type != 0) {
                func_020168a4(tbl[i].spr, 1);
                if (Fx32(data_02139104 << 12) >= tbl[i].spr->x && Fx32(data_021390f8 << 12) >= tbl[i].spr->y &&
                    Fx32(data_02139104 << 12) <= tbl[i].spr->x + Fx32(0x28000) &&
                    Fx32(data_021390f8 << 12) <= tbl[i].spr->y + Fx32(0x30000)) {
                    self->sel = i;
                    func_020168a4(tbl[i].spr, 0);
                }
            }
        }
        if (self->sel != -1) {
            self->dx = Fx32(data_02139104 << 12) - tbl[self->sel].spr->x;
            self->dy = Fx32(data_021390f8 << 12) - tbl[self->sel].spr->y;
        }
    }
    if (data_0213d81c->trig && self->f306 == 0 && self->sel != -1) {
        u16 x;
        u16 y;
        x                     = data_0213d81c->x;
        data_02139104         = x;
        y                     = data_0213d81c->y;
        data_021390f8         = y;
        tbl[self->sel].spr->x = Fx32(x << 12) - self->dx;
        tbl[self->sel].spr->y = Fx32(y << 12) - self->dy;
    }
    if (data_0213d81c->off && self->f306 == 0 && self->sel != -1) {
        if (func_02007a50(self, data_02139104, data_021390f8, tbl, self->sel) != 0) {
            self->sel = -1;
            return;
        }
        if (Drop(self, data_02139104, data_021390f8, tbl, self->sel) == 0) {
            tbl[self->sel].spr->x = tbl[self->sel].x;
            tbl[self->sel].spr->y = tbl[self->sel].y;
            self->sel             = -1;
        } else {
            Finish(self);
        }
    }
}
}
