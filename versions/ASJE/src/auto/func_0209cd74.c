/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BgCnt {
    u16 pri : 2;
    u16 charBase : 3;
    u16 rest : 11;
} BgCnt;

typedef struct Obj {
    u8 pad0[0x650];
    u8 map[32][48];
    u8 padc50[0xc69 - 0xc50];
    u8 flag;
} Obj;

typedef struct Tile {
    u32 w[8];
} Tile;

extern BgCnt data_021248b0;
extern BgCnt data_021248b4;
extern s32 data_027e0000;

/* Draws the 48x32 grid into the BG tiles in VRAM. Each cell becomes a 4x4 block of pixels, so one 8x8 tile
   holds 2x2 cells: v0 is its upper four rows and v1 its lower four. */
void func_0209cd74(Obj *o) {
    s32 y;
    s32 j;
    u32 *p;
    u32 cb;
    s32 x;
    s32 x1;
    s32 y1;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 v0;
    u32 v1;

    if (o->flag) {
        cb = data_021248b4.charBase;
    } else {
        cb = data_021248b0.charBase;
    }
    for (y = 0; y < 32; y += 2) {
        j  = y >> 1;
        y1 = y + 1;
        p  = (u32 *) &((Tile *) ((cb << 14) + ((data_027e0000 << 21) + 0x6000000)))[j * 32 + 0x24];
        for (x = 0; x < 48; x += 2) {
            x1   = x + 1;
            a    = o->map[y][x1];
            b    = o->map[y][x];
            v0   = (a << 28) | (a << 24) | (a << 20) | (a << 16) | (b << 12) | (b << 8) | (b << 4) | b;
            c    = o->map[y1][x1];
            d    = o->map[y1][x];
            v1   = (c << 28) | (c << 24) | (c << 20) | (c << 16) | (d << 12) | (d << 8) | (d << 4) | d;
            *p++ = v0;
            *p++ = v0;
            *p++ = v0;
            *p++ = v0;
            *p++ = v1;
            *p++ = v1;
            *p++ = v1;
            *p++ = v1;
        }
    }
}
