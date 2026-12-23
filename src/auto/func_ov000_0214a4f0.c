/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y, w, h;
} R4;

typedef struct {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x1a];
} Tbl;

typedef struct {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 flag;
} Ent;

typedef struct {
    u8 pad0[0x28];
    Ent e[3];
} Obj;

extern Tbl data_ov000_0214ebd8[];
s32 func_020f5d18(s32, s32);
s32 func_020f5eb8(s32, s32);
void func_ov000_02149e70(Obj *, s32, s32, R4);
void func_ov000_0214a370(Obj *, s32, s32);
void func_ov000_0214a400(Obj *, s32, s32, s32);

static inline s32 GetAttr(Obj *o, u32 i, u8 px, u8 py) {
    Ent *e       = &o->e[i];
    const Tbl *t = &data_ov000_0214ebd8[e->type];
    s32 y        = py;
    s32 x        = px;
    u8 ry        = t->y0 - t->y1;
    u8 rx        = t->x0 - t->x1;
    if (x >= rx && x < rx + t->w && y >= ry && y < ry + t->h) {
        return e->attr[(y - ry) * t->w + (x - rx)];
    }
    return 0xf;
}

static inline R4 GetRect(const Tbl *t) {
    R4 r;
    r.x = t->x0 - t->x1;
    r.y = t->y0 - t->y1;
    r.w = t->w;
    r.h = t->h;
    return r;
}

static inline void Redraw(Obj *o, R4 r) {
    s32 x, y;
    s32 x0 = r.x >> 3;
    s32 y0 = r.y >> 3;
    s32 w  = (r.w + 7) >> 3;
    s32 h  = (r.h + 7) >> 3;
    for (y = 0; y <= h; y++) {
        for (x = 0; x <= w; x++) {
            func_ov000_0214a370(o, x0 + x, y0 + y);
        }
    }
}

static inline u16 Sqrt(u32 n) {
    *(volatile u16 *) 0x40002b0 = 0;
    *(volatile u32 *) 0x40002b8 = n;
    while (*(volatile u16 *) 0x40002b0 & 0x8000) {
    }
    return *(volatile u16 *) 0x40002b4;
}

void func_ov000_0214a4f0(Obj *o, s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 dx, dy;
    s32 n;
    s32 a;
    s32 sx, sy;
    s32 px, py;
    s32 fx, fy;
    s32 j;
    u32 i;
    s32 v;
    u8 mx, my;

    dx = x1 - x0;
    dy = y1 - y0;
    n  = dx < 0 ? -dx : dx;
    if ((dy < 0 ? -dy : dy) > n) {
        n = dy < 0 ? -dy : dy;
    }
    if (n > 0) {
        a  = func_020f5d18(0x10000, Sqrt(n));
        sx = func_020f5eb8(dx << 12, n << 12);
        sy = func_020f5eb8(dy << 12, n << 12);
        fx = x0 << 12;
        fy = y0 << 12;
        px = x0;
        py = y0;
        for (j = 0; j <= n; j++) {
            func_ov000_0214a400(o, px, py, a);
            fy += sy;
            fx += sx;
            py = (fy + 0x800) >> 12;
            px = (fx + 0x800) >> 12;
        }
    } else {
        func_ov000_0214a400(o, x0, y0, 0x10000);
    }
    mx = (x0 + x1) >> 1;
    my = (y0 + y1) >> 1;
    for (i = 0; i < 3; i++) {
        if (o->e[i].type != 5 && o->e[i].f0c < 0xa00) {
            v = GetAttr(o, i, mx, my);
            if (v == 0xd) {
                o->e[i].f0c += 14;
            } else if (v == 0xc) {
                o->e[i].f0c += 7;
            } else if (v == 4) {
                o->e[i].f0c += 2;
            } else if (v == 3) {
                o->e[i].f0c += 1;
            }
            if (o->e[i].f0c >= 0xa00) {
                o->e[i].f0c = 0xa00;
                if (o->e[i].flag != 0) {
                    func_ov000_02149e70(o, i, 0, (R4) {0, 0, 0, 0});
                    Redraw(o, GetRect(&data_ov000_0214ebd8[o->e[i].type]));
                }
            }
        }
    }
}
