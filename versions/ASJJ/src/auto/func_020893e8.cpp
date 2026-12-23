/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Pt {
    u16 x;
    u16 y;
};

struct SPt {
    s16 x;
    s16 y;
};

struct Grid {
    s16 x, y;
    s16 w, h;
    s16 cw, ch;
    s16 nx, ny;
};

struct BgCnt {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 ext : 1;
    u16 size : 2;
};

struct V {
    virtual void f0();
    virtual void f1();
};

struct Touch {
    u8 flags;
    u8 pad[0x29];
    Pt p;
};

struct Tbl {
    u8 n;
    u8 pad[3];
    s32 base;
};

struct O {
    void *rects;
    Grid g;
    BgCnt bg;
    u16 pad16;
    V *items[16];
    u8 *x58;
    u16 x5c[0x13];
    s16 x82;
    s16 x84;
    u16 ids[0x1b];
    u8 xac[0x10];
    u8 count;
    u8 max;
    u8 page;
    s8 sel;
    u8 xc0;
    u8 xc1;
    u16 baseId;
};

extern "C" {
extern Touch *data_0213d43c;
extern s32 data_027e0000;
extern Tbl data_021224bc[];
s32 func_0204f69c(Touch *, Pt, void *, s32, s32 *);
s32 func_0204f758(Touch *, Pt, Grid *, SPt *);
void func_0203c778(u8 *, s32, s32, s32, s32, u16);
void func_02051dbc(BgCnt);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
s32 func_0205134c(s32, s32, s32, u8 *, s32);
void func_020d54a8(s32);
void func_020891ec(void *, u8 *);
void func_020165b4(u8 *, s32);

static inline void DrawCell(O *o, s32 i, s32 color) {
    u8 *name;
    s32 x;
    s32 y;

    name = func_020524a8(i + data_021224bc[o->page].base);
    x    = o->g.x + o->g.cw * (i % 9) + 8;
    y    = o->g.y + o->g.ch * (i / 9) + 4;
    func_02051dbc(o->bg);
    func_02051b54(4, color, -1);
    func_0205134c(o->ids[i], x, y, name, 1);
}

static inline s32 InRect(u16 px, u16 py, u16 x, u16 y, u16 w, u16 h) {
    s32 hit;
    if (px >= x && px < x + w && py >= y && py < y + h) {
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

static inline void Backspace(O *o) {
    if (o->count != 0) {
        o->count--;
        if (o->items[o->count] != 0) {
            o->items[o->count]->f1();
        }
        o->items[o->count] = 0;
        o->x82 -= o->xac[o->count];
        o->x5c[o->count] = 0;
    }
}

s32 func_020893e8(O *o) {
    Touch *tp;
    Pt p;
    SPt cell;
    s32 sel;
    u32 idx;
    s32 ret;
    u8 *name;
    s32 i;
    s32 id;
    s32 x;
    s32 y;

    tp = data_0213d43c;
    if ((((u32) (tp->flags << 27)) >> 31) != 0) {
        p = tp->p;
        if (func_0204f69c(tp, p, o->rects, 3, &sel) != 0) {
            if (sel != o->page) {
                id      = o->baseId + 1;
                o->page = sel;
                func_0203c778((u8 *) ((data_027e0000 << 21) + 0x6000000 + (o->bg.screenBase << 11)), o->g.x >> 3, o->g.y >> 3,
                              (o->g.nx * 19 + 7) >> 3, (o->g.ny * 30 + 7) >> 3, o->baseId);
                func_02051dbc(o->bg);
                func_02051b54(4, 6, -1);
                for (i = 0; i < data_021224bc[o->page].n; i++) {
                    name      = func_020524a8(i + data_021224bc[o->page].base);
                    x         = o->g.x + o->g.cw * (i % 9) + 8;
                    y         = o->g.y + o->g.ch * (i / 9) + 4;
                    o->ids[i] = id;
                    id        = func_0205134c(id, x, y, name, 1);
                }
                func_020d54a8(0x15a);
                return sel + 0xc37;
            }
        } else if (func_0204f758(data_0213d43c, p, &o->g, &cell) != 0) {
            idx = cell.y * 9 + cell.x;
            if (idx >= data_021224bc[o->page].n) {
                return 0xc3b;
            }
            ret    = idx + data_021224bc[o->page].base;
            name   = func_020524a8(ret);
            o->sel = idx;
            DrawCell(o, o->sel, 9);
            func_020891ec(o, name);
            func_020d54a8(0x16b);
            return ret;
        } else {
            if (InRect(p.x, p.y, o->g.x + 0x45, o->g.y + 0x51, 0x20, 0x18) != 0) {
                o->sel = 0x1a;
                func_020165b4(o->x58, 1);
                Backspace(o);
                func_020d54a8(0x160);
                return 0xc3a;
            }
        }
    } else if ((((u32) (tp->flags << 26)) >> 31) != 0) {
        i = o->sel;
        if (i != -1) {
            if (i == 0x1a) {
                func_020165b4(o->x58, 0);
            } else {
                DrawCell(o, i, 6);
            }
            o->sel = -1;
        }
    }
    return 0xc3b;
}
}
