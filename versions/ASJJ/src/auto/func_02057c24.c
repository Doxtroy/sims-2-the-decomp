/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_027e0000;

typedef struct {
    u8 pad0[0x10];
    s32 mode;
    u8 pad14[0x34 - 0x14];
    u8 text[0x434 - 0x34];
    u8 text2[0x538 - 0x434];
    s32 flag;
    s32 x;
    s32 count;
    s32 h;
    s32 y;
    u8 pad54c[0x550 - 0x54c];
    s32 w;
    s32 sel;
    u16 tiles[32][32];
    u8 pad[0xd98 - 0x558 - 0x800];
    s32 screen;
    u32 tile;
    s32 pal;
} O;

void func_0203cae4(s32 layer, s32 tile, s32 col);
s32 func_0205134c(s32 a, s32 b, s32 c, u8 *p, s32 d);
s32 func_0205161c(s32 a, s32 b, s32 c, s32 d, u8 *p, s32 e);
s32 func_020516b8(u8 *p, s32 w);
void func_02057af4(O *o, u16 *t, s32 k);

static inline void CopyRow(O *o, s32 i) {
    u16 *src = (u16 *) (data_027e0000 * 0x200000 + 0x6000000 + o->screen * 0x800) + (i * 32 + 1);
    s32 j;
    for (j = 1; j < ((o->w - 16) >> 3) + 1; j++) {
        o->tiles[i][j] = *src++;
    }
    o->tiles[i][0]                              = (o->tile + 4) | (o->pal << 12);
    o->tiles[i][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 6) | (o->pal << 12);
}

void func_02057c24(O *o) {
    s32 row;
    s32 n;
    s32 i;
    s32 j;
    u16 *src;

    func_0203cae4(0, (u16) (o->tile + 5), (u16) (o->pal * 16 + 12));
    o->x     = (u16) (o->tile + 0x37);
    o->count = 1;
    if (o->flag != 0) {
        o->x = func_0205134c(o->x, o->w >> 1, o->count * 8 + 3, o->text2, 1);
        o->count += 4;
    }
    func_0205161c(o->x, 8, o->count * 8 + 3, o->w - 16, o->text, 0);
    row = 1;
    n   = func_020516b8(o->text, o->w - 16);
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 32; j++) {
            o->tiles[i][j] = o->tile | (o->pal << 12);
        }
    }
    for (i = 1; i < ((o->w - 16) >> 3) + 1; i++) {
        o->tiles[0][i] = (o->tile + 2) | (o->pal << 12);
    }
    o->tiles[0][0]                              = (o->tile + 1) | (o->pal << 12);
    o->tiles[0][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 3) | (o->pal << 12);
    if (o->flag != 0) {
        s32 k;
        for (k = 1; k < 3; k++) {
            CopyRow(o, k);
        }
        for (i = 1; i < ((o->w - 16) >> 3) + 1; i++) {
            o->tiles[3][i] = (o->tile + 0xb) | (o->pal << 12);
        }
        o->tiles[3][0]                              = (o->tile + 0xa) | (o->pal << 12);
        o->tiles[3][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 0xc) | (o->pal << 12);
        for (i = 1; i < ((o->w - 16) >> 3) + 1; i++) {
            o->tiles[4][i] = (o->tile + 0x80b) | (o->pal << 12);
        }
        o->tiles[4][0]                              = (o->tile + 0x80a) | (o->pal << 12);
        o->tiles[4][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 0x80c) | (o->pal << 12);
        row += 4;
    }
    {
        s32 m;
        for (m = row; m < row + n * 2; m++) {
            CopyRow(o, m);
        }
    }
    row += n * 2;
    if (o->mode != 3) {
        for (i = 1; i < ((o->w - 16) >> 3) + 1; i++) {
            o->tiles[row][i] = (o->tile + 0xb) | (o->pal << 12);
        }
        o->tiles[row][0]                              = (o->tile + 0xa) | (o->pal << 12);
        o->tiles[row][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 0xc) | (o->pal << 12);
        for (i = row + 1; i < row + 4; i++) {
            for (j = 1; j < ((o->w - 16) >> 3) + 1; j++) {
                o->tiles[i][j] = (o->tile + 0xe) | (o->pal << 12);
            }
            o->tiles[i][0]                              = (o->tile + 0xd) | (o->pal << 12);
            o->tiles[i][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 0xf) | (o->pal << 12);
        }
        o->sel = row + 1;
        func_02057af4(o, &o->tiles[0][0], 3);
        for (i = 1; i < ((o->w - 16) >> 3) + 1; i++) {
            o->tiles[(u32) (row + 4)][i] = (o->tile + 0x11) | (o->pal << 12);
        }
        o->tiles[(u32) (row + 4)][0]                              = (o->tile + 0x10) | (o->pal << 12);
        o->tiles[(u32) (row + 4)][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 0x12) | (o->pal << 12);
        row += 5;
    } else {
        for (i = 1; i < ((o->w - 16) >> 3) + 1; i++) {
            o->tiles[row][i] = (o->tile + 8) | (o->pal << 12);
        }
        o->tiles[row][0]                              = (o->tile + 7) | (o->pal << 12);
        o->tiles[row][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 9) | (o->pal << 12);
        row += 1;
    }
    o->count = row;
    o->h     = 0x60 - o->count * 4;
}
