/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x0;
    s32 count;
    s32 x8;
    u8 *data;
    s32 x10;
    s32 x14;
} Tbl;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 stride;
    s32 x10;
    s32 x14;
} Def;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0xa];
    u8 x12;
    u8 x13;
    s32 idx;
    s32 i;
    u8 x1c;
    u8 x1d;
    u8 x1e;
    u8 x1f;
} Entry;

extern Tbl data_0213d8bc[];
extern Def data_0211e71c[];
extern u8 *data_0213d86c[];

void func_0203b7b8(void *, s32, void *);

void func_0204ddcc(u32 unused, s32 idx) {
    Tbl *t = &data_0213d8bc[idx];
    s32 i;
    s32 stride;
    u8 *list;
    Def *d;
    u16 *q;
    s32 n;
    s32 ok;
    s32 x0;
    u16 sum;
    Entry *e;
    s32 off;
    s32 doff;

    i = 0;
    if (t->count <= 0) {
        return;
    }
    d      = &data_0211e71c[idx];
    off    = 0;
    stride = d->stride;
    doff   = 0;
    do {
        list = data_0213d86c[idx];
        e    = (Entry *) (list + off);
        func_0203b7b8(t->data + doff, 0x14, e);
        e->idx = idx;
        e->i   = i;
        e->x1f = 0;
        e->x1c = 0;
        x0     = *(s32 *) (list + off);
        if (x0 != d->x0) {
            ok = 0;
        } else if (e->x4 != d->x4) {
            ok = 0;
        } else {
            ok = 1;
        }
        e->x1d = ok;
        if (e->x1d) {
            sum = 0;
            q   = (u16 *) e;
            n   = 0x14;
            n >>= 1;
            while (n--) {
                sum += *q++;
            }
            if (sum != 0) {
                e->x1e = 0;
                e->x1f = 1;
                goto next;
            }
        }
        if (e->x12 & 1) {
            e->x1e = 1;
            e->x1f = 1;
        }
    next:
        off += 0x20;
        doff += stride;
        i++;
    } while (i < t->count);
}
