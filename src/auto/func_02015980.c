/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Oam {
    u32 y : 8;
    u32 rs : 2;
    u32 mode : 2;
    u32 mosaic : 1;
    u32 dbl : 1;
    u32 shape : 2;
    u32 x : 9;
    u32 aff : 3;
    u32 hf : 1;
    u32 vf : 1;
    u32 size : 2;
    u32 tile : 10;
    u32 prio : 2;
    u32 pal : 4;
    u32 pad : 16;
} Oam;

typedef struct Res {
    u16 data;
    u16 hdr;
} Res;

typedef struct Obj {
    u8 pad0[0x10];
    Oam oam;
    u8 pad18[3];
    u8 idx;
    u16 cnt;
    u8 pad1e[2];
    Res *res;
    u8 pad24[0xc];
    s32 f30;
    s32 f34;
    u8 pad38[0xe];
    u16 tile;
    u8 f48;
    u8 mode;
    u8 pad4a[0xe];
    s32 px;
    s32 py;
    u8 pad60[0x12];
    u8 n0;
    u8 n1;
} Obj;

typedef struct OamMgr {
    u8 *cur;
    u8 *disp;
    u8 bufA[0x800];
    u8 bufB[0x800];
    u8 pad[0x321];
    u8 n;
    u8 pad2[2];
} OamMgr;

typedef struct WH {
    u8 w;
    u8 h;
} WH;

typedef struct Raw4 {
    u8 b[4];
} Raw4;

typedef union Cell {
    Raw4 raw;
    struct {
        s32 x : 9;
        s32 y : 9;
        u32 size : 2;
        u32 shape : 2;
        u32 tile : 10;
    } f;
} Cell;

typedef struct SPos {
    s16 x;
    s16 y;
} SPos;

typedef struct Pos {
    s32 x;
    s32 y;
} Pos;

typedef struct Loc {
    Oam oam;
    SPos p;
    Pos pos;
    Oam attr;
    Cell cell;
} Loc;

u8 *func_0204456c(u16);
s32 func_02015efc(s32 *);
void func_02015ee8(Oam *, Oam *);
void func_0203a6d4(s32, s32, WH *);
s32 func_02017214(void);
s32 func_020494a0(s32, Oam *);
void func_02049180(s32);

extern s32 data_027e0000;
extern u8 data_0213c239[];
extern u32 data_021393fc;
extern OamMgr data_0213af10[];

s32 func_02015980(Obj *o) {
    Loc loc;
    WH wh;
    u16 tile;
    Raw4 *src;
    s32 t;
    s32 n;
    u8 *d8;
    s32 flag;
    u8 *bank;
    u8 *base;
    u16 off;
    s32 s0;
    s32 s1;
    s32 d;
    s32 v;

    if (o->tile == 0xFFFF) {
        return 0;
    }
    loc.oam   = o->oam;
    loc.pos.x = o->px;
    loc.pos.y = o->py;
    flag      = o->mode & 2;
    if (o->f48 == 0) {
        loc.p.x   = loc.pos.x >> 12;
        loc.p.y   = loc.pos.y >> 12;
        loc.oam.x = loc.p.x;
        o->oam.x  = loc.oam.x;
        loc.oam.y = loc.p.y;
        o->oam.y  = loc.oam.y;
        if (o->mode & 0x20) {
            flag |= 1;
        }
        bank  = func_0204456c(o->res->hdr);
        base  = bank + 0xc;
        off   = ((u16 *) (bank + 0xc))[o->idx];
        src   = (Raw4 *) (base + off + 0xa + bank[0xb] * 6 + bank[0xa] * 2);
        tile  = o->tile;
        s0    = func_02015efc(&o->f30);
        s1    = func_02015efc(&o->f34);
        n     = base[off] & 0x1f;
        o->n0 = *(u8 *) ((u32) data_0213c239 + data_027e0000 * 0x132c);
        if (n != 0) {
            d8 = loc.cell.raw.b;
            for (; n != 0; n--) {
                d8[0] = src->b[0];
                d8[1] = src->b[1];
                d8[2] = src->b[2];
                d8[3] = src->b[3];
                func_02015ee8(&loc.attr, &loc.oam);
                loc.attr.tile  = tile + (loc.cell.f.tile << o->oam.dbl);
                loc.attr.size  = loc.cell.f.size;
                loc.attr.shape = loc.cell.f.shape;
                func_0203a6d4(loc.attr.shape, loc.attr.size, &wh);
                if (loc.attr.rs == 0) {
                    if (loc.attr.hf == 1) {
                        d = -(loc.cell.f.x + wh.w);
                    } else {
                        d = loc.cell.f.x;
                    }
                } else {
                    t = s0 * (loc.cell.f.x + ((u32) wh.w >> 1));
                    if (t >= 0) {
                        d = (t + data_021393fc) >> func_02017214();
                    } else {
                        d = -(-t + data_021393fc) >> func_02017214();
                    }
                    if (loc.attr.rs == 3) {
                        d -= wh.w;
                    } else {
                        d -= (u32) wh.w >> 1;
                    }
                }
                loc.attr.x = loc.p.x + d;
                if (loc.attr.rs == 0) {
                    if (loc.attr.vf == 1) {
                        d = -(loc.cell.f.y + wh.h);
                    } else if ((u8) flag & 2) {
                        d             = -(loc.cell.f.y + wh.h);
                        loc.attr.vf   = 1;
                        loc.attr.prio = 0;
                    } else {
                        d = loc.cell.f.y;
                    }
                } else {
                    t = s1 * (loc.cell.f.y + ((u32) wh.h >> 1));
                    if (t >= 0) {
                        d = (t + data_021393fc) >> 16;
                    } else {
                        d = -((-t + data_021393fc) >> 16);
                    }
                    if (loc.attr.rs == 3) {
                        d -= wh.h;
                    } else {
                        d -= (u32) wh.h >> 1;
                    }
                }
                v = loc.p.y + d;
                src++;
                if (v + 0x40 >= 0 && v + 0x40 <= 0x100) {
                    loc.attr.y = v;
                    func_020494a0(data_0213af10[data_027e0000].n, &loc.attr);
                    if ((u8) flag & 3) {
                        func_02049180(data_0213af10[data_027e0000].n - 1);
                    }
                }
            }
        }
        o->n1 = *(u8 *) ((u32) data_0213c239 + data_027e0000 * 0x132c);
    } else {
        o->oam.x    = loc.pos.x >> 12;
        o->oam.y    = loc.pos.y >> 12;
        o->oam.tile = o->tile;
        n           = o->cnt;
        for (; n > 0; n--) {
            if (o->mode & 0x20) {
                func_02049180(data_0213af10[data_027e0000].n);
            }
            func_020494a0(data_0213af10[data_027e0000].n, &o->oam);
            o->oam.x += 0x20;
            o->oam.tile += o->oam.size << 2;
        }
    }
    return 1;
}
