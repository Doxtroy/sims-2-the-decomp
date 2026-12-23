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
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Obj {
    u8 pad[0x50];
    Vec2 pos;
};

struct Item {
    u16 *type;
    Obj *obj;
    Vec2 pos;
    u8 sel;
    u8 pad11[3];
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 b3 : 1;
    u8 pressed : 1;
    u8 released : 1;
    u8 pad1[0x29];
    u16 x;
    u16 y;
};

struct Self {
    u8 pad[0x2d4];
    Fx32 dx;
    Fx32 dy;
    s32 cur;
    s32 last;
    u8 pad2e4[0x2f0 - 0x2e4];
    u8 state;
    u8 side;
    u8 pad2f2[2];
    u8 mode;
    u8 pad2f5[0x2fb - 0x2f5];
    u8 moved;
    u8 pad2fc[0x306 - 0x2fc];
    u8 busy;
    u8 pad307;
    u8 a308[0x18];
    u8 a320[0x18];
};

extern "C" {
extern Touch *data_0213d81c;
extern u16 data_021390fc;
extern u16 data_02139100;
extern u16 data_02139108;
extern u16 data_0213910c;
u8 func_0200864c(Self *self, Item *tbl, s32 apply);
void func_020062a8(Self *self, u16 *px, u16 *py, u16 *qx, u16 *qy, Item *tbl);
void func_02007c64(Self *self, Item *tbl, u8 sel);
s32 func_02007a50(Self *self, s32 x, s32 y, Item *tbl, s32 sel);
void func_020081f0(Self *self, Item *tbl, s32 idx, s32 flag, u8 arg5);
s32 func_020d5880(s32 se);
void func_02008458(Self *self, s32 idx, s32 sel, Item *tbl);
void func_02050a78(u8 *, s32);
void func_0200367c(Self *self, s32);

static inline void TryPlay(Self *self, u16 x, u16 y, Item *tbl, s32 sel) {
    if (sel != -1 && x <= 0x50 && y <= 0x36) {
        func_02007c64(self, tbl, sel);
    }
}

static inline s32 TryDrop(Self *self, u16 x, u16 y, Item *tbl, s32 sel) {
    s32 ret = 0;
    if (sel != -1 && x >= 0xd0 && x <= 0xf8 && y >= 5 && y <= 0x35) {
        func_020081f0(self, tbl, (u8) sel, 0, 1);
        ret = 1;
        func_020d5880(0x124);
    }
    return ret;
}

void func_02005198(Self *self, Item *tbl) {
    u8 i;
    s32 dx;
    s32 dy;

    if (func_0200864c(self, tbl, 0) != 0) {
        if (data_0213d81c->pressed && self->busy == 0) {
            func_020062a8(self, &data_02139108, &data_0213910c, &data_02139100, &data_021390fc, tbl);
        }
        if (data_0213d81c->held && self->busy == 0) {
            if (self->cur != -1) {
                u16 x                     = data_0213d81c->x;
                data_02139108             = x;
                u16 y                     = data_0213d81c->y;
                data_0213910c             = y;
                tbl[self->cur].obj->pos.x = Fx32(x << 12) - self->dx;
                tbl[self->cur].obj->pos.y = Fx32(y << 12) - self->dy;
            }
            if (self->cur != -1) {
                for (i = 0; i < 10; i++) {
                    if (tbl[i].obj != NULL && tbl[i].sel != 0) {
                        tbl[i].obj->pos.x = tbl[self->cur].obj->pos.x - tbl[self->cur].pos.x + tbl[i].pos.x;
                        tbl[i].obj->pos.y = tbl[self->cur].obj->pos.y - tbl[self->cur].pos.y + tbl[i].pos.y;
                    }
                }
            }
        }
        if (!data_0213d81c->released) {
            return;
        }
        if (self->busy != 0) {
            return;
        }
        if (self->cur == -1) {
            return;
        }
        TryPlay(self, data_02139108, data_0213910c, tbl, self->cur);
        func_02007a50(self, data_02139108, data_0213910c, tbl, self->cur);
        if (!TryDrop(self, data_02139108, data_0213910c, tbl, self->cur)) {
            for (i = 0; i < 10; i++) {
                if (tbl[i].type != NULL) {
                    if (tbl[i].sel == 0) {
                        tbl[i].obj->pos.x = tbl[i].pos.x;
                        tbl[i].obj->pos.y = tbl[i].pos.y;
                    } else {
                        tbl[i].obj->pos.x = tbl[i].pos.x;
                        tbl[i].obj->pos.y = tbl[i].pos.y - Fx32(0x8000);
                    }
                }
            }
            if (self->moved != 0 && self->cur == self->last) {
                dy = data_0213910c - data_021390fc;
                dx = data_02139108 - data_02139100;
                if (dx * dx + dy * dy < 0x10) {
                    func_02008458(self, self->cur, 0, tbl);
                    self->moved = 0;
                }
            } else {
                self->moved = 1;
            }
            self->last = self->cur;
            self->cur  = -1;
        } else {
            self->cur   = -1;
            self->last  = -1;
            self->state = 6;
            if (self->mode != 0) {
                return;
            }
            if (self->side == 1) {
                func_02050a78(self->a308, 0);
            } else {
                func_02050a78(self->a320, 0);
            }
            func_0200367c(self, 0x69f);
        }
    } else {
        self->state = 2;
    }
}
}
