/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 size;
    s32 x4;
    s32 y8;
    u16 w;
    u16 h;
    u8 pad10[4];
    u8 n;
    u8 n2;
    u8 pad16[6];
    s32 offs[1];
} Map;

typedef struct Room Room;
typedef struct Item Item;

struct Item {
    u8 pad0[0x108];
    s32 hw;
    s32 hh;
    u8 pad110[0x18];
    Room *room;
    u8 pad12c[4];
    u8 *def;
    u8 pad134[0x18];
    s32 x;
    s32 y;
    u8 pad154[8];
    s32 spot;
};

struct Room {
    u8 pad0[0xc4];
    s32 px;
    s32 py;
    u8 padcc[0x18];
    Item *items[23];
    Map *map;
};

extern u8 *data_0213e434;

static inline u8 *Tiles(Map *m) {
    return (u8 *) (m->n * 4) + (s32) &m->offs[0];
}

static inline u8 *Spots(Map *m) {
    return (u8 *) (m->n2 * 8) + (s32) ((u8 *) m->size + (s32) Tiles(m));
}

u8 func_020c0404(Item *p, s32 x, s32 y, s32 w, s32 h) {
    s32 i2;
    s32 j2;
    Map *mq;
    Item *q;
    s32 tile;
    Map *m;
    s32 qh;
    Room *o;
    s32 i3;
    s32 y0;
    u8 t;
    s32 j1;
    s32 h4;
    u8 *g;
    Map *mp;
    s32 w4;
    s32 i1;
    u8 t2;
    s32 x0;

    o = p->room;
    m = o->map;
    if (x < 0 || y < 0 || x + w >= m->w || y + h >= m->h) {
        return 0;
    }
    tile = Tiles(m)[(u32) ((x + 1) + (y + 1) * m->w)];
    if (*(s32 *) (p->def + 0x30) == 0) {
        mp = o->map;
        y0 = y - 2;
        x0 = x - 2;
        w4 = w * 2 + 4;
        h4 = h * 2 + 4;
        if (x0 < 0 || y0 < 0 || x0 + w4 >= m->w || y0 + h4 >= m->h) {
            return 0;
        }
        for (j1 = y0; j1 < y0 + h4; j1++) {
            for (i1 = x0; i1 < x0 + w4; i1++) {
                t = Tiles(mp)[(u32) (mp->w * j1 + i1)];
                if (t != tile || t == 0xff) {
                    return 0;
                }
            }
        }
    } else {
        mq = o->map;
        for (j2 = y; j2 < y + h * 2; j2++) {
            for (i2 = x; i2 < x + w * 2; i2++) {
                t2 = Tiles(mq)[(u32) (i2 + j2 * mq->w)];
                if (t2 != tile || t2 == 0xff) {
                    if (p->spot != Spots(mq)[(u32) (i2 + j2 * mq->w)]) {
                        return 0;
                    }
                }
            }
        }
    }
    g = data_0213e434 + 0x41f8;
    for (i3 = 0; i3 < *(s32 *) (g + *(s32 *) (g + 0x2e0) * 0x58 + 0x54); i3++) {
        q = o->items[i3];
        if (q != p) {
            qh = q->hh * 2;
            if (x < q->x + q->hw * 2 && x + w * 2 > q->x && y < q->y + qh && y + h * 2 > q->y) {
                return 0;
            }
        }
    }
    if (x <= o->px && x + w * 2 >= o->px) {
        if (y <= o->py && y + w * 2 >= o->py) {
            return 0;
        }
    }
    return 1;
}
