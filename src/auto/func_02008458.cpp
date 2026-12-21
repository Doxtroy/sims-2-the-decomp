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

extern "C" {
void func_020168a4(void *, s32);

static inline void Deselect(Item *it) {
    it->sel = 0;
    if (it->obj != NULL) {
        func_020168a4(it->obj, 1);
    }
}

void func_02008458(void *o, s32 idx, s32 sel, Item *items) {
    u8 k;
    u16 t;

    if (idx == -1) {
        return;
    }
    if (items[idx].type == NULL) {
        return;
    }
    items[idx].sel = sel;
    if (items[idx].obj != NULL) {
        if (items[idx].sel) {
            func_020168a4(items[idx].obj, 0);
        } else {
            func_020168a4(items[idx].obj, 1);
        }
    }
    if (sel == 1) {
        for (k = 0; k < 10; k++) {
            if (k != idx && items[k].type != NULL) {
                t = *items[idx].type;
                if (t >= 8 && t <= 0x12) {
                    Deselect(&items[k]);
                } else if (t != *items[k].type) {
                    Deselect(&items[k]);
                }
            }
            if (items[k].type != NULL) {
                if (items[k].sel) {
                    items[k].obj->pos.x = items[k].pos.x;
                    items[k].obj->pos.y = items[k].pos.y - Fx32(0x8000);
                } else {
                    items[k].obj->pos.x = items[k].pos.x;
                    items[k].obj->pos.y = items[k].pos.y;
                }
            }
        }
    } else {
        if (items[idx].type != NULL) {
            items[idx].obj->pos.x = items[idx].pos.x;
            items[idx].obj->pos.y = items[idx].pos.y;
        }
    }
}
}
