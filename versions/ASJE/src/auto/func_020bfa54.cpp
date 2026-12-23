/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

struct V2 {
    s32 x, y;
};

struct Door {
    s32 pos;
    u8 flags;
    u8 floor;
    u8 lo;
    u8 hi;
};

struct Map {
    s32 off;
    s32 x;
    s32 z;
    u16 w;
    u16 h;
    u8 pad10[4];
    u8 n;
    u8 n2;
    u8 pad16[6];
    s32 floors[1];

    u8 *Tiles() {
        return (u8 *) (n * 4) + (s32) &floors[0];
    }
    Door *GetDoor(s32 i) {
        s32 at;
        s32 k;
        at = n;
        k  = off;
        at = (s32) &floors[at];
        k += at;
        return (Door *) k + i;
    }
    Door *GetDoor(s32 *tab, s32 i) {
        s32 at;
        s32 k;
        at = n;
        k  = off;
        at = (s32) &tab[at];
        k += at;
        return (Door *) k + i;
    }
    u8 *Spots(s32 *tab) {
        return (u8 *) (n2 * 8) + (s32) ((u8 *) off + (s32) ((u8 *) (n * 4) + (s32) tab));
    }
    u8 *Spots() {
        return (u8 *) (n2 * 8) + (s32) ((u8 *) off + (s32) Tiles());
    }
};

struct Room {
    u8 pad0[0x28];
    u16 pal[16];
    V2 posA;
    V2 posB;
    u8 useB;
    u8 pad59[0x140 - 0x59];
    Map *map;
};

struct Def {
    u8 pad0[0x20];
    s32 w;
    s32 h;
};

struct Thing {
    u8 pad0[4];
    u32 flags;
};

struct Item {
    u8 pad0[0x80];
    s32 px;
    s32 py;
    u8 pad88[8];
    u8 sub90[0x14];
    u32 attr;
    u8 pada8[0x108 - 0xa8];
    s32 hw;
    s32 hh;
    u8 pad110[0x18];
    Room *room;
    Thing *thing;
    Def *def;
    u8 pad134[0x10];
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 oldX;
    s32 oldY;
    s32 spot;
    s32 oldSpot;
    u8 pad164[4];
    u8 dir;
    u8 pad169[3];
    u8 used;
};

// Stack copies of the by-value fixed-point arguments, in slot order.
struct Frame {
    s32 cellX;
    s32 cellZ;
    s32 origX;
    s32 divX;
    s32 origZ;
    s32 divZ;
    s32 posX;
    s32 posY;
};

extern "C" {
extern const u16 data_0212760c[];
s32 func_020f5d7c(s32, s32);
void func_020be6d8(u8 *, s32, s32);
void func_020c0158(Item *);
u8 func_020c033c(Item *, s32, s32, s32, s32);
void func_020c1dec(Thing *, s32, s32, s32, Map *);
void func_020d5880(s32);
void func_0203f140(void *, s32, s32);
void func_020c11b0(Room *, Thing *, s32);
void func_020c0244(Item *);
}

static inline s32 Abs(s32 a) {
    a = a < 0 ? -a : a;
    return a;
}

static inline s32 Min(s32 a, s32 b) {
    return a < b ? a : b;
}

extern "C" void func_020bfa54(Item *p) {
    Room *room;
    s32 t;
    const V2 *pp;
    s32 cx;
    volatile Frame fr;
    s32 px;
    s32 py;
    s32 old;
    s32 best;
    s32 x;
    s32 ok;
    s32 y;
    s32 hh2;
    s32 hw2;
    s32 cy;
    s32 found;
    s32 j2;
    s32 j;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 ii;
    s32 xe;
    s32 spot;
    u8 dir;
    Map *m;
    s32 *tab;
    Door *d;
    s32 yEnd;
    s32 xEnd;
    s32 org;
    s32 org2;
    s32 row;
    Room *q;
    s32 sel;
    s32 col;
    s32 k;
    Room *q2;
    s32 k2;

    room    = p->room;
    pp      = room->useB ? &room->posB : &room->posA;
    best    = 6;
    m       = room->map;
    fr.posX = px = pp->x;
    fr.posY = py = pp->y;
    old          = p->spot;
    x            = ((p->px >> 12) + (p->ox >> 12) - 40 + (px >> 12)) >> 2;
    y            = ((p->py >> 12) + (p->oy >> 12) - 24 + (py >> 12)) >> 2;
    p->spot      = -1;
    hh2          = (p->hh << 1) >> 1;
    hw2          = (p->hw << 1) >> 1;
    cx           = x + hw2;
    cy           = y + hh2;
    found        = 0;
    for (j = cy - 5; j <= cy + 5; j++) {
        if (j >= 0 && j < m->h) {
            for (i = cx - 5; i <= cx + 5; i++) {
                if (i >= 0 && i < m->w) {
                    t = m->Spots()[(u32) (j * m->w + i)];
                    if ((u8) t != 0xff) {
                        dx   = Abs(cx - i);
                        dy   = Abs(cy - j);
                        dist = Min(dx, dy);
                        if (t == old || dist < best) {
                            p->spot = t;
                            best    = dist;
                            if (t == old) {
                                found = 1;
                                break;
                            }
                        }
                    }
                }
            }
            if (found) {
                break;
            }
        }
    }
    spot = p->spot;
    if (spot >= 0 && spot != old) {
        dir = m->GetDoor(spot)->flags;
        ok  = 1;
        if (hw2 != hh2 && (p->dir & 1) != (dir & 1)) {
            ok = 0;
            for (j2 = y + hw2 - 5; j2 <= y + hw2 + 5; j2++) {
                if (j2 >= 0 && j2 < m->h) {
                    for (ii = x + hh2 - 5, xe = x + hh2 + 5; ii <= xe; ii++) {
                        if (ii >= 0 && ii < m->w) {
                            if ((u8) spot == m->Spots()[(u32) (j2 * m->w + ii)]) {
                                ok = 1;
                                break;
                            }
                        }
                    }
                    if (ok) {
                        break;
                    }
                }
            }
        }
        if (ok) {
            p->dir = dir;
            if (p->dir & 1) {
                func_020be6d8(p->sub90, p->def->h, p->def->w);
            } else {
                func_020be6d8(p->sub90, p->def->w, p->def->h);
            }
        } else {
            p->spot = old;
        }
    }
    p->x = x;
    p->y = y;
    if (p->spot >= 0) {
        tab  = m->floors;
        d    = m->GetDoor(tab, p->spot);
        yEnd = y + p->hh * 2;
        xEnd = x + p->hw * 2;
        if (d->flags & 1) {
            p->used = y >= d->lo && yEnd <= d->hi + 1;
            if (p->used) {
                fr.cellX = 0x2000;
                fr.divX  = 0x2000;
                org      = m->x;
                fr.origX = org;
                col      = func_020f5d7c(d->pos - org, 0x2000) >> 12;
                for (; y < yEnd; y++) {
                    if (p->spot != m->Spots(tab)[(u32) (col + y * m->w)]) {
                        p->used = 0;
                        break;
                    }
                }
            }
        } else {
            p->used = x >= d->lo && xEnd <= d->hi + 1;
            if (p->used) {
                fr.cellZ = 0x2000;
                fr.divZ  = 0x2000;
                org2     = m->z;
                fr.origZ = org2;
                row      = func_020f5d7c(d->pos - org2, 0x2000) >> 12;
                for (; x < xEnd; x++) {
                    if (p->spot != m->Spots(tab)[(u32) (x + row * m->w)]) {
                        p->used = 0;
                        break;
                    }
                }
            }
        }
        if (p->used) {
            func_020c0158(p);
            p->used = func_020c033c(p, p->x, p->y, p->hw, p->hh);
        }
    } else {
        p->used = 0;
    }
    if (p->used) {
        func_020c1dec(p->thing, p->spot, (p->dir & 1) ? p->y : p->x, 0, p->room->map);
        p->thing->flags |= 1;
        if (p->oldX != p->x || p->oldY != p->y || p->oldSpot != p->spot) {
            func_020d5880(0x14e);
        }
        p->oldX    = p->x;
        p->oldY    = p->y;
        p->oldSpot = p->spot;
        p->attr    = (p->attr & ~0xf000) | 0xb000;
        q          = p->room;
        sel        = ((Door *) ((u8 *) m->off + (s32) m->Tiles()))[p->spot].floor;
        for (k = 0; k < q->map->n; k++) {
            *(u16 *) ((u8 *) q + (k + 3) * 2 + 0x28) = data_0212760c[(k == sel) + 3];
        }
        func_0203f140(q->pal, 0xf0, 0x10);
        func_020c11b0(p->room, p->thing, p->spot);
    } else {
        p->attr = (p->attr & ~0xf000) | 0xc000;
        q2      = p->room;
        for (k2 = 0; k2 < q2->map->n; k2++) {
            *(u16 *) ((u8 *) q2 + (k2 + 3) * 2 + 0x28) = data_0212760c[3];
        }
        func_0203f140(q2->pal, 0xf0, 0x10);
    }
    func_020c0244(p);
}
