/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct R4 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x14];
    u16 f1a;
    u8 pad1c[4];
};

struct Ent {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 pad0f;
};

struct Obj {
    u8 pad0[0x28];
    Ent e[3];
    u8 pad58[0xc8];
    u8 map[1];
};

extern "C" {
extern Tbl data_ov000_0214ebd8[];
}

static inline R4 GetRect(const Tbl *t) {
    R4 r;
    r.x = t->x0 - t->x1;
    r.y = t->y0 - t->y1;
    r.w = t->w;
    r.h = t->h;
    return r;
}

extern "C" void func_ov000_02149e70(Obj *o, s32 i, s32 mode, R4 r) {
    R4 rc;
    s32 ry, rx;
    s32 x0, y0, x1, y1;
    s32 w, h;
    s32 x, y;
    u8 *attr;
    u8 *map;
    const Tbl *t;

    t  = &data_ov000_0214ebd8[o->e[i].type];
    rc = GetRect(&data_ov000_0214ebd8[o->e[i].type]);
    x0 = rc.x;
    y0 = rc.y;
    rx = x0;
    ry = y0;
    x1 = x0 + rc.w - 1;
    y1 = y0 + rc.h - 1;
    if (r.x != 0 || r.y != 0 || r.w != 0 || r.h != 0) {
        if (x0 > r.x + r.w) {
            return;
        }
        if (y0 > r.y + r.h) {
            return;
        }
        if (x1 < r.x) {
            return;
        }
        if (y1 < r.y) {
            return;
        }
        if (x0 < r.x) {
            x0 = r.x;
        }
        if (y0 < r.y) {
            y0 = r.y;
        }
        if (x1 > r.x + r.w) {
            x1 = r.x + r.w;
        }
        if (y1 > r.y + r.h) {
            y1 = r.y + r.h;
        }
    }
    attr = o->e[i].attr + (y0 - ry) * t->w;
    map  = o->map + y0 * 256;
    w    = x1 - x0;
    h    = y1 - y0;
    map += x0;
    attr += x0 - rx;
    if (mode == 1) {
        for (y = 0; y <= h; y++) {
            for (x = 0; x <= w; x++) {
                if (map[x] >= 0xc0) {
                    if (attr[x] <= 2) {
                        map[x] = 0xc3;
                    } else if (attr[x] <= 4) {
                        map[x] = 0xc4;
                    } else if (attr[x] <= 13) {
                        map[x] = 0xc1;
                    }
                }
            }
            map += 0x100;
            attr += t->w;
        }
    } else {
        for (y = 0; y <= h; y++) {
            for (x = 0; x <= w; x++) {
                if (map[x] >= 0xc0) {
                    if (attr[x] <= 4) {
                        map[x] = 0xc2;
                    } else if (attr[x] <= 13) {
                        map[x] = 0xc1;
                    }
                }
            }
            map += 0x100;
            attr += t->w;
        }
    }
}
