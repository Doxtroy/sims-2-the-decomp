/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

struct Rect {
    union {
        struct {
            u8 x0, y0, x1, y1;
        };
        u32 w;
    };
    Rect() {}
    Rect(const Rect &r) {
        w = r.w;
    }
};

typedef struct {
    u8 x, y, type;
} Obj;

typedef struct {
    u8 pad0[0x74];
    Obj objs[16];
    u8 pad1[0xa8 - 0xa4];
    s32 a8;
    u8 pad2[0xc0 - 0xac];
    u8 c0;
    u8 c1;
} Game;

extern "C" {
extern Game *data_0213e598;
extern Rect data_02124838[];
extern u8 data_02124800[];

void func_020d5680(s32, s32);
}

static inline s32 Overlap(Rect a, Rect b) {
    if (a.x1 <= b.x0 || a.y1 <= b.y0 || a.x0 >= b.x1 || a.y0 >= b.y1) {
        return 0;
    }
    return 1;
}

extern "C" void func_0209bb64(void) {
    s32 i;
    Obj *o;
    Rect a;
    Rect b;
    Rect c;
    Rect d;

    for (i = 0; i < 16; i++) {
        o = &data_0213e598->objs[i];
        if (o->type == 4) {
            continue;
        }
        o->y += data_02124800[o->type];
        a.x0 = o->x + data_02124838[o->type].x0;
        a.y0 = o->y + data_02124838[o->type].y0;
        a.x1 = o->x + data_02124838[o->type].x1;
        a.y1 = o->y + data_02124838[o->type].y1;
        b.x0 = data_0213e598->c0;
        b.y0 = 0x70;
        b.x1 = data_0213e598->c0 + 8;
        b.y1 = 0x78;
        c    = a;
        d    = b;
        if (Overlap(c, d)) {
            data_0213e598->c1 = 1;
            o->type           = 4;
            func_020d5680(0x1f, data_0213e598->a8 + 0x78);
        } else if (o->y >= 0x7b) {
            o->type = 4;
        }
    }
}
