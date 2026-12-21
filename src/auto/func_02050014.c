/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 data;
    u16 hdr;
} Res;

typedef struct {
    u8 pad0[2];
    u8 w;
    u8 h;
    u16 off;
} Cell;

typedef struct {
    u8 pad0[6];
    u16 n;
    u8 pad8[4];
    u16 tbl[1];
} Hdr;

u32 func_0204fd48(u8 *map, s32 n, u32 start);
u8 *func_0204456c(u16 id);
void func_020429e8(u8 *src, u32 dst);
extern u8 data_0213d9b8[];
extern s32 data_027e0000;

static inline void LoadCells(Res *res, u32 start) {
    s32 off;
    u32 k;
    u32 dst;
    Hdr *hdr;
    Cell *c;

    hdr = (Hdr *) func_0204456c(res->hdr);
    off = 0;
    for (k = 0; k < hdr->n; k++) {
        c   = (Cell *) ((u8 *) hdr + 0xc + hdr->tbl[k]);
        dst = off + ((data_027e0000 << 21) + 0x6400000 + (start << 5));
        off += (c->w * c->h) / 2;
        func_020429e8(func_0204456c(res->data) + c->off, dst);
    }
}

u32 func_02050014(Res *res, u32 size, s32 mode) {
    u32 ret;
    u32 n;
    u32 start;
    u32 cur;
    u32 idx;
    u32 end;
    s32 bit;
    s32 mask;
    s32 bank;

    if (mode == 0) {
        n = size >> 6;
    } else {
        n = size >> 5;
    }
    ret = func_0204fd48(data_0213d9b8 + (data_027e0000 << 7), n, 0);
    if (ret == 0xFFFF) {
        return 0xFFFF;
    }
    start = (u16) ret;
    end   = start + (u16) n;
    cur   = start;
    if (cur < end) {
        bank = data_027e0000;
        do {
            idx = cur >> 3;
            bit = cur & 7;
            if (bit == 0 && end - cur >= 8) {
                mask = 0xFF;
                cur += 8;
            } else {
                mask = 1 << bit;
                cur += 1;
            }
            (data_0213d9b8 + (bank << 7))[idx] |= mask;
        } while (cur < end);
    }
    if (res != NULL) {
        if (mode == 0) {
            LoadCells(res, start);
        } else {
            LoadCells(res, start);
        }
    }
    return ret;
}
