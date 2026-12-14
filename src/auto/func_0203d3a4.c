/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0203d3a4Rect {
    s32 x, y, w, h;
} Func0203d3a4Rect;
typedef struct Func0203d3a4Ent {
    u8 unk_00[0x18];
    Func0203d3a4Rect a;
    Func0203d3a4Rect b;
    u8 unk_38[0x74 - 0x38];
} Func0203d3a4Ent;
typedef struct Func0203d3a4Obj {
    u8 unk_00[8];
    Func0203d3a4Ent e[4];
} Func0203d3a4Obj;

Func0203d3a4Obj *func_0203d3a4(Func0203d3a4Obj *g) {
    Func0203d3a4Ent *e = g->e;
    do {
        e->a.x = 0;
        e->a.y = 0;
        e->a.w = 0;
        e->a.h = 0;
        e->b.x = 0;
        e->b.y = 0;
        e->b.w = 0;
        e->b.h = 0;
        e++;
    } while (e != g->e + 4);
    return g;
}
