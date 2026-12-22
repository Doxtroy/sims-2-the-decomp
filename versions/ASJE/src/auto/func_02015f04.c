/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Res {
    u16 data;
    u16 hdr;
} Res;

typedef struct Cell {
    u8 pad0[4];
    u16 off;
} Cell;

typedef struct Obj {
    u8 pad0[4];
    u32 flags;
    u8 pad8[8];
    u32 lo : 13;
    u32 dbl : 1;
    u32 hi : 18;
    u32 tid : 10;
    u32 rest : 22;
    u8 pad18[2];
    u8 prev;
    u8 idx;
    u8 pad1c[4];
    Res *res;
    u8 pad24[0x20];
    u16 size;
    u16 tile;
    u8 pad48;
    u8 mode;
    u8 slot;
} Obj;

typedef struct Entry {
    s32 key;
    Res *res;
    u16 tiles[16];
    u8 cnt[15];
    u8 last;
} Entry;

extern Entry *data_021392c0[];
extern s32 data_027e0000;
extern void *data_02139e64;

s32 func_02016468(Obj *o);
s32 func_02048070(void *);
void func_0204ff14(u16, u16, u8);
s32 func_0204ff9c(Res *, u16, u32);
u8 *func_020444f4(u16);
void func_0204ff70(Obj *, u8 *);

u8 func_02015f04(Obj *o, s32 arg1) {
    u32 mode;
    u32 flags;
    u16 tile;
    s32 ok;
    s32 ret;
    u16 size;
    u32 idx;
    u8 *bank;
    Cell *cell;

    mode  = o->mode;
    flags = o->flags;
    ret   = 1;
    ok    = 0;
    if (arg1 == 1 && (flags & 0x40000000) && !(flags & 2) && ((flags & 0x80) || o->tile == 0xFFFF)) {
        ok = 1;
    }
    if (ok) {
        size = func_02016468(o);
        if (mode & 3) {
            if (mode & 1) {
                if ((data_021392c0[data_027e0000][o->slot].res != o->res ||
                     data_021392c0[data_027e0000][o->slot].cnt[0] == 0 ||
                     o->idx != data_021392c0[data_027e0000][o->slot].last) &&
                    data_021392c0[data_027e0000][o->slot].key != func_02048070(data_02139e64)) {
                    if (o->tile == 0xFFFF) {
                        data_021392c0[data_027e0000][o->slot].cnt[0]++;
                    } else {
                        func_0204ff14(o->tile, o->size, o->dbl);
                        o->tile = 0xFFFF;
                    }
                    data_021392c0[data_027e0000][o->slot].res      = o->res;
                    tile                                           = func_0204ff9c(0, size, 0);
                    data_021392c0[data_027e0000][o->slot].last     = o->idx;
                    data_021392c0[data_027e0000][o->slot].tiles[0] = tile;
                    data_021392c0[data_027e0000][o->slot].key      = func_02048070(data_02139e64);
                } else {
                    if (o->tile == 0xFFFF) {
                        data_021392c0[data_027e0000][o->slot].cnt[0]++;
                    }
                    ret  = 0;
                    tile = data_021392c0[data_027e0000][o->slot].tiles[0];
                }
            } else {
                idx = o->idx;
                if (data_021392c0[data_027e0000][o->slot].cnt[idx] != 0) {
                    tile = data_021392c0[data_027e0000][o->slot].tiles[idx];
                    ret  = 0;
                } else {
                    tile                                             = func_0204ff9c(0, size, 0);
                    data_021392c0[data_027e0000][o->slot].tiles[idx] = tile;
                }
                data_021392c0[data_027e0000][o->slot].cnt[idx]++;
                if (idx != o->prev && o->tile != 0xFFFF) {
                    data_021392c0[data_027e0000][o->slot].cnt[o->prev]--;
                    if (data_021392c0[data_027e0000][o->slot].cnt[o->prev] == 0) {
                        func_0204ff14(o->tile, o->size, o->dbl);
                        o->tile                                              = 0xFFFF;
                        data_021392c0[data_027e0000][o->slot].tiles[o->prev] = 0xFFFF;
                    }
                }
            }
        } else {
            if (o->tile != 0xFFFF) {
                func_0204ff14(o->tile, o->size, o->dbl);
            }
            tile = func_0204ff9c(0, size, o->dbl);
        }
        if (tile == 0xFFFF) {
            tile = 0xFFFF;
            ret  = 0;
            size = ret;
        }
        o->tile = tile;
        o->tid  = tile;
        o->size = size;
        if (ret == 1) {
            bank = func_020444f4(o->res->hdr);
            cell = (Cell *) (bank + 0xc + ((u16 *) (bank + 0xc))[o->idx]);
            func_0204ff70(o, func_020444f4(o->res->data) + cell->off);
        }
        o->flags &= ~0x80;
    }
    o->prev = o->idx;
    return ret;
}
