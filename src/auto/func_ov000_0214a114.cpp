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

extern "C" s32 func_ov000_0214a114(Obj *o, s32 i) {
    Ent *e;
    const Tbl *t;
    s32 x;
    R4 rc;
    u8 *attr;
    u8 *map;
    s32 y;
    s32 score;

    e     = &o->e[i];
    t     = &data_ov000_0214ebd8[e->type];
    score = t->f1a * 4;
    rc    = GetRect(&data_ov000_0214ebd8[o->e[i].type]);
    map   = o->map + rc.y * 256 + rc.x;
    attr  = o->e[i].attr;

    for (y = 0; y < t->h; y++) {
        for (x = 0; x < t->w; x++) {
            if (map[x] >= 0xc0) {
                switch (attr[x]) {
                    case 1:
                    case 2:
                    case 12:
                        score -= 2;
                        break;
                    case 3:
                        score -= 1;
                        break;
                    case 4:
                        score += 4;
                        break;
                    case 13:
                        score -= 3;
                        break;
                }
            }
        }
        map += 0x100;
        attr += t->w;
    }
    score = score * (0xa00 - e->f0c) / 0xc800;
    if (score <= 0) {
        score = 1;
    }
    return score;
}
