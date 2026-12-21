/* compiler: 1.2/sp2p3 */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef struct Ent {
    u8 pad0[0x1c];
    s32 x;
    s32 y;
    s32 f24;
    s32 idx;
    s32 mx;
    s32 my;
} Ent;
typedef struct MapInfo {
    u16 *tiles;
    u8 w;
    u8 h;
    u8 pad[2];
} MapInfo;
extern Ent *data_0213f920;
extern MapInfo data_02126138[];
extern u8 *data_0213f928;
s32 func_020b60d8(void) {
    Ent *e  = data_0213f920;
    s32 idx = e->idx;
    s32 py;
    s32 my;
    s32 px;
    u16 *tiles;
    s32 i;
    s32 w;
    s32 h;
    s32 mx;
    s32 sub;
    s32 row;
    u8 *pix;
    s32 dx;
    u16 t;
    if (idx < 0) {
        return 0;
    }
    py    = (e->y >> 12) + 2;
    px    = e->x >> 12;
    mx    = e->mx >> 12;
    row   = e->my >> 12;
    w     = data_02126138[idx].w;
    h     = data_02126138[idx].h;
    tiles = data_02126138[idx].tiles;
    if ((py < row) || (py >= (row + (h * 8)))) {
        return 0;
    }
    if (((px + 8) < mx) || (px >= (mx + (w * 8)))) {
        return 0;
    }
    sub = py - row;
    row = w * (sub >> 3);
    sub = (sub & 7) << 3;
    pix = data_0213f928;
    for (i = 0; i < 8; i++, px++) {
        dx = px - mx;
        t  = *((u16 *) (((u8 *) tiles) + ((row + (dx >> 3)) << 1)));
        if ((*((u8 *) ((((u32) pix) + (t << 6)) + (sub + (dx & 7))))) != 0) {
            return 1;
        }
    }

    return 0;
}
