/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f59a4(s32, s32);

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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f59a4(v, b.v));
    }
};

struct Spr {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x50 - 0x8];
    Fx32 x;
    Fx32 y;
};

struct Ent {
    Spr *obj;
    Fx32 angle;
    Fx32 radius;
    Fx32 speed;
    Fx32 f10;
    Fx32 scale;
    u8 used;
    u8 held;
    u16 id;
};

struct Obj {
    u8 pad0[0x24];
    u8 touch;
    u8 pad25;
    u16 sel;
    Ent ent[10];
};

struct Item {
    u8 id;
    u8 pad1[3];
};

struct Page {
    Item item[21];
    s32 cnt;
};

struct Inv {
    Page page[8];

    bool Has(u8 id) {
        for (s32 i = 0; i < 6; i++) {
            for (s32 j = 0; j < page[i].cnt; j++) {
                if (page[i].item[j].id == id) {
                    return true;
                }
            }
        }
        return false;
    }
};

struct Quest {
    u8 pad0[0x3c];
    u16 f3c;
};

struct Board {
    u8 pad[4];
};

struct Save {
    u8 pad0[0x2164];
    s32 f215c;
    u8 pad2160[0x21dc - 0x2160];
    Board board;
    u8 pad21e0[0x41f8 - 0x21e0];
    Inv inv;
};

extern "C" {
extern s16 data_0212ae60[];
extern Save *data_0213df5c;
extern u16 data_ov017_0214bfc8[];
extern u8 data_ov017_0214c038[][8];
s32 func_02081e40(Board *, s32, s32);
Quest *func_02081db8(Board *, s32, s32);
s32 func_0204cbc0(s32, s32);
s32 func_020646f8(Save *, s32);
void *func_020468a0(u32, s32, s32);
Spr *func_020170bc(void *, s32);
void func_020499bc(Spr *, u16 *);
void func_02016700(Spr *, u8 *);
void func_0201689c(Spr *, s32);
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(data_0212ae60[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(data_0212ae60[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

static inline Spr *NewSpr() {
    void *p = func_020468a0(0x74, 0, 4);
    if (p != 0) {
        p = func_020170bc(p, 0);
    }
    return (Spr *) p;
}

static inline s32 RandomItem() {
    s32 id;
    if (func_020646f8(data_0213df5c, 0x20) && data_0213df5c->f215c < 6) {
        id = func_0204cbc0(0x186, 0x1a0);
    } else {
        id = func_0204cbc0(0x186, 0x19f);
    }
    if (id == 0x19b) {
        if (!data_0213df5c->inv.Has(0x64)) {
            id = 0x194;
        }
    }
    return id;
}

static inline void SetJunk(Obj *o, u8 i) {
    u8 r = func_0204cbc0(1, 3);
    switch (r) {
        case 1:
            o->ent[i].id = 0x186;
            break;
        case 2:
            o->ent[i].id = 0x187;
            break;
        case 3:
            o->ent[i].id = 0x188;
            break;
        default:
            o->ent[i].id = 0x186;
            break;
    }
}

/* Puts a new random item in the first free entry of the orbit around (0x80, 0x53) */
extern "C" void func_ov017_0214b2fc(Obj *o) {
    u8 i;
    u8 r;

    for (i = 0; i < 10; i++) {
        if (o->ent[i].used) {
            continue;
        }
        if (func_02081e40(&data_0213df5c->board, 0x86c, -1)) {
            r = func_0204cbc0(0, 100);
            if (r < 70) {
                o->ent[i].id = 0x18a;
            } else {
                SetJunk(o, i);
            }
        } else if (func_02081e40(&data_0213df5c->board, 0x864, -1)) {
            r = func_0204cbc0(0, 100);
            if (r < 60) {
                o->ent[i].id = func_02081db8(&data_0213df5c->board, 0x864, -1)->f3c + 0x187;
            } else if (r < 70) {
                o->ent[i].id = RandomItem();
            } else {
                SetJunk(o, i);
            }
        } else {
            r = func_0204cbc0(0, 100);
            if (r < 10) {
                o->ent[i].id = RandomItem();
            } else {
                SetJunk(o, i);
            }
        }
        o->ent[i].obj = NewSpr();
        func_020499bc(o->ent[i].obj, &data_ov017_0214bfc8[o->ent[i].id - 0x186]);
        func_02016700(o->ent[i].obj, data_ov017_0214c038[o->ent[i].id - 0x186]);
        o->ent[i].obj->flags |= 0x10;
        o->ent[i].angle  = Fx32(func_0204cbc0(0, 360) << 12);
        o->ent[i].radius = Fx32(0x3c000);
        o->ent[i].speed  = Fx32(func_0204cbc0(10, 50) << 12) / Fx32(0xa000);
        o->ent[i].scale  = Fx32(0x1000);
        o->ent[i].f10    = Fx32(func_0204cbc0(1, 4) << 12) / Fx32(0xa000);
        o->ent[i].obj->x = Cos(o->ent[i].angle * Fx32(0x47)) * o->ent[i].radius + Fx32(0x80000);
        o->ent[i].obj->y = Sin(o->ent[i].angle * Fx32(0x47)) * o->ent[i].radius + Fx32(0x53000);
        o->ent[i].used   = 1;
        o->ent[i].held   = 0;
        func_0201689c(o->ent[i].obj, 3);
        return;
    }
}
