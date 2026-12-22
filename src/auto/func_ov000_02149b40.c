/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
} Tbl;

typedef struct Fill {
    void *ent;
    const Tbl *t;
    s32 x;
    s32 y;
    u8 *map;
    u8 *attr;
    u32 *visited; /* 5 words (160 bits) per row */
    u8 fail;
    u8 depth;
} Fill;

/* Recursive scanline flood fill: marks the open span around (x, y), then the rows above and below. */
void func_ov000_02149b40(void *o, Fill *f) {
    s32 i;
    s32 l;
    s32 r;
    s32 x;
    u32 start;
    u32 mask;
    u32 bit;

    if (f->depth >= 100) {
        f->fail = 1;
        return;
    }
    f->depth++;

    x     = f->x;
    start = 1 << (x & 31);

    l   = x;
    bit = start;
    while (f->attr[l] == 13 || f->attr[l] == 12 || (f->attr[l] <= 4 && *(f->map + l + (f->t->x0 - f->t->x1)) < 0xc0)) {
        f->visited[l >> 5] |= bit;
        l--;
        bit >>= 1;
        if (bit == 0) {
            bit = 0x80000000;
        }
    }

    r   = x;
    bit = start;
    while (f->attr[r] == 13 || f->attr[r] == 12 || (f->attr[r] <= 4 && *(f->map + r + (f->t->x0 - f->t->x1)) < 0xc0)) {
        f->visited[r >> 5] |= bit;
        r++;
        bit <<= 1;
        if (bit == 0) {
            bit = 1;
        }
    }

    if (f->attr[l] >= 14 || f->attr[r] >= 14) {
        f->fail = 1;
        return;
    }

    f->y--;
    f->map -= 0x100;
    f->attr -= f->t->w;
    f->visited -= 5;
    mask = 1 << ((l + 1) & 31);
    bit  = mask;
    for (i = l + 1; i < r && f->fail == 0; i++) {
        if (!(bit & f->visited[i >> 5])) {
            u8 v = f->attr[i];
            if (v == 13 || (*(f->map + i + (f->t->x0 - f->t->x1)) < 0xc0 && v <= 12)) {
                f->x = i;
                func_ov000_02149b40(o, f);
            }
        }
        bit <<= 1;
        if (bit == 0) {
            bit = 1;
        }
    }

    f->y += 2;
    f->map += 0x200;
    f->attr += f->t->w * 2;
    f->visited += 10;
    for (l++; l < r && f->fail == 0; l++) {
        if (!(mask & f->visited[l >> 5])) {
            u8 v = f->attr[l];
            if (v == 13 || (*(f->map + l + (f->t->x0 - f->t->x1)) < 0xc0 && v <= 12)) {
                f->x = l;
                func_ov000_02149b40(o, f);
            }
        }
        mask <<= 1;
        if (mask == 0) {
            mask = 1;
        }
    }

    f->y--;
    f->map -= 0x100;
    f->attr -= f->t->w;
    f->visited -= 5;
    f->depth--;
}
