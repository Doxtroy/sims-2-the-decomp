/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

typedef struct {
    s16 x, y;
} Pt;

typedef struct {
    s32 x, y;
} V2;

typedef struct {
    u8 pad[0x50];
    s32 x;
    s32 y;
} Spr;

typedef struct {
    u8 count;
    u8 pad[3];
    s32 base;
} Ent;

typedef struct {
    u32 f0;
    Pt pos;
    Pt sz8;
    Pt cell;
    Pt grid;
    BgCnt bg;
    u16 pad16;
    u32 arr[16];
    Spr *spr;
    u8 f5c;
    u8 pad5d[0x21];
    Pt a;
    Pt b;
    u16 ids[0x23];
    u8 padbc;
    u8 fbd;
    u8 fbe;
    u8 padbf;
    u8 fc0;
    u8 padc1;
    u16 fc2;
    u8 fc4;
} Obj;

void func_0203c988(BgCnt *, u16);
void func_02050718(s32, s32, s32, s32, s32);
void *func_020468a0(s32, s32, s32);
Spr *func_020170bc(void *, s32);
void func_02049b14(Spr *, u8);
void func_02016700(Spr *, void *);
void func_0201689c(Spr *, u8);
void func_0203c778(u8 *, s32, s32, s32, s32, u16);
void func_02051dbc(BgCnt);
void func_02051b54(s32, s32, s32);
s32 func_020524a8(s32);
s32 func_0205134c(s32, s32, s32, s32, s32);

extern s32 data_027e0000;
extern u8 data_021224b4[];
extern Ent data_021224bc[];

void func_02089954(Obj *o, u32 a1, u8 a2, Pt p4, Pt p5, BgCnt bg, u16 id, u8 a8, u8 a9) {
    s32 i;
    s32 j;
    s32 n;
    void *m;
    s32 x;
    s32 y;
    volatile V2 v;
    volatile V2 t;
    s32 r;

    o->fc4    = 1;
    o->f0     = a1;
    o->bg     = bg;
    o->fc2    = id;
    o->fc0    = a9;
    o->fbd    = a2;
    o->a.x    = p4.x;
    o->a.y    = p4.y;
    o->b.x    = p4.x;
    o->b.y    = p4.y;
    o->f5c    = 0;
    o->pos.x  = p5.x;
    o->pos.y  = p5.y;
    o->cell.x = 19;
    o->cell.y = 30;
    o->sz8.x  = 19;
    o->sz8.y  = 30;
    o->grid.x = 9;
    o->grid.y = 3;
    for (j = 0; j < 16; j++) {
        o->arr[j] = 0;
    }
    func_0203c988(&o->bg, o->fc2);
    func_02050718(0x2e, 0x2e, 0x20, 0x21, 0);
    func_02050718(0x2e, 0x2e, 0x20, 0x21, 1);
    m = func_020468a0(0x74, 0, 4);
    if (m != NULL) {
        m = func_020170bc(m, 0);
    }
    o->spr    = m;
    x         = (p5.x + 0x55) << 12;
    y         = (p5.y + 0x61) << 12;
    v.x       = x;
    t.x       = x;
    o->spr->x = x;
    v.y       = y;
    t.y       = y;
    o->spr->y = y;
    func_02049b14(o->spr, a8);
    func_02016700(o->spr, data_021224b4);
    func_0201689c(o->spr, o->fc0);
    n      = o->fc2 + 1;
    o->fbe = 0;
    func_0203c778((u8 *) ((data_027e0000 << 21) + 0x6000000 + (o->bg.screenBase << 11)), o->pos.x >> 3, o->pos.y >> 3,
                  (o->grid.x * 19 + 7) >> 3, (o->grid.y * 30 + 7) >> 3, o->fc2);
    func_02051dbc(o->bg);
    func_02051b54(4, 6, -1);
    for (i = 0; i < data_021224bc[o->fbe].count; i++) {
        r         = func_020524a8(i + data_021224bc[o->fbe].base);
        x         = o->pos.x + o->cell.x * (i % 9) + 8;
        y         = o->pos.y + o->cell.y * (i / 9) + 4;
        o->ids[i] = n;
        n         = func_0205134c(n, x, y, r, 1);
    }
}
