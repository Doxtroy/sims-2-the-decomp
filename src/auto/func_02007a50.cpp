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
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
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

struct Self {
    u8 pad[0x2f4];
    u8 mode;
};

extern "C" {
extern u8 *data_0213e434;
s32 func_020d59bc(s32 se);
void func_020168a4(void *, s32);

static inline void Deselect(Item *it) {
    it->sel = 0;
    if (it->obj != NULL) {
        func_020168a4(it->obj, 1);
    }
}

s32 func_02007a50(Self *self, s32 x, s32 y, Item *tbl, s32 sel) {
    s32 ret = 0;
    u8 i;
    u8 k;

    if (sel != -1) {
        for (i = 0; i < 10; i++) {
            if (i != sel && tbl[sel].obj != NULL) {
                if (Fx32(x << 12) >= tbl[i].pos.x && Fx32(x << 12) <= tbl[i].pos.x + Fx32(0x28000) &&
                    Fx32(y << 12) >= tbl[i].pos.y && Fx32(y << 12) <= tbl[i].pos.y + Fx32(0x30000)) {
                    u8 tsel;
                    u16 *ttype;
                    Obj *tobj;
                    if (self->mode != 0) {
                        (*(u8 **) (data_0213e434 + 0x479c))[0x426] = 4;
                        (*(u8 **) (data_0213e434 + 0x479c))[0x42d] = sel;
                        (*(u8 **) (data_0213e434 + 0x479c))[0x42e] = i;
                    }
                    func_020d59bc(0x124);
                    tsel          = tbl[i].sel;
                    ttype         = tbl[i].type;
                    tobj          = tbl[i].obj;
                    tbl[i].sel    = tbl[sel].sel;
                    tbl[i].type   = tbl[sel].type;
                    tbl[i].obj    = tbl[sel].obj;
                    tbl[sel].sel  = tsel;
                    tbl[sel].type = ttype;
                    tbl[sel].obj  = tobj;
                    for (k = 0; k < 10; k++) {
                        Deselect(&tbl[k]);
                    }
                    if (tbl[i].obj != NULL) {
                        tbl[i].obj->pos = tbl[i].pos;
                    }
                    if (tbl[sel].obj != NULL) {
                        tbl[sel].obj->pos = tbl[sel].pos;
                    }
                    ret = 1;
                    break;
                }
            }
        }
    }
    return ret;
}
}
