/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 *tiles;
    u8 w;
    u8 h;
} Sprite;

typedef struct {
    s32 x0;
    s32 state;
    s32 x;
    s32 y;
    s32 velX;
    s32 velY;
    s32 timer;
    s32 frame;
    s32 score;
    s32 best;
    s32 sound;
} Game;

extern Game *data_0213e598;
extern u8 *data_0213e59c;
extern u8 *data_0213e594;
extern const char data_02134d9c[];
extern const u16 data_02124cf0[];
extern const u16 data_02124ce0[];
extern const u16 data_02124cbc[];
extern const Sprite data_02124cc0;
extern const Sprite data_02124cc8;
extern const Sprite data_02124cd8;

void func_02108100(char *, const char *, s32);
s32 func_020f5b84(s32, s32);
s32 func_020d5880(s32);
void func_020d54c8(s32);

static inline s32 ToInt(s32 v) {
    return v >> 12;
}

static inline void DrawTile(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213e594 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213e59c + i * 0x80 + x;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
        *dst++  = *src++;
    }
}

static inline void DrawTileMasked(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213e594 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213e59c + i * 0x80 + x;
        s32 j;
        for (j = x; j < x + 8; j++) {
            if (*src != 0) {
                *dst = *src;
            }
            src++;
            dst++;
        }
    }
}

static inline void DrawSprite(const Sprite *s, s32 frame, s32 x, s32 y) {
    u16 *tiles = s->tiles + s->h * (frame * s->w);
    s32 i;
    s32 j;

    for (j = 0; j < s->h; j++) {
        for (i = 0; i < s->w; i++) {
            u32 idx = i + j * s->w;
            DrawTileMasked(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

void func_020a0f34(void) {
    char buf[12];
    s32 i;
    s32 n;
    s32 m;
    s32 y;
    s32 x;
    s32 tile;

    func_02108100(buf, data_02134d9c, data_0213e598->score);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02124cf0[buf[i] - '0'], i * 8, 0);
    }
    func_02108100(buf, data_02134d9c, data_0213e598->best);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02124cf0[buf[i] - '0'], 0x58 + i * 8, 0);
    }
    DrawTile(data_02124ce0[0], 0, 8);
    DrawTile(data_02124ce0[1], 0x78, 8);
    DrawTile(data_02124ce0[2], 0, 0x78);
    DrawTile(data_02124ce0[3], 0x78, 0x78);
    for (n = 8; n < 0x78; n += 8) {
        DrawTile(data_02124ce0[4], n, 8);
        DrawTile(data_02124ce0[5], n, 0x78);
    }
    for (m = 0x10; m < 0x78; m += 8) {
        DrawTile(data_02124ce0[7], 0, m);
        DrawTile(data_02124ce0[6], 0x78, m);
    }
    tile = data_02124cbc[(data_0213e598->timer >> 3) & 1];
    for (y = 0x10; y < 0x78; y += 8) {
        for (x = 8; x < 0x78; x += 8) {
            DrawTile(tile, x, y);
        }
    }
    switch (data_0213e598->state) {
        case 0:
            DrawSprite(&data_02124cc0, (data_0213e598->frame >> 3) & 1, ToInt(data_0213e598->x), ToInt(data_0213e598->y));
            break;
        case 1:
            DrawSprite(&data_02124cc8, func_020f5b84(data_0213e598->frame >> 2, 3), ToInt(data_0213e598->x),
                       ToInt(data_0213e598->y));
            break;
        case 2:
            DrawSprite(&data_02124cd8, func_020f5b84(data_0213e598->frame >> 2, 3), ToInt(data_0213e598->x),
                       ToInt(data_0213e598->y));
            break;
    }
    if (data_0213e598->state != 0 && !(data_0213e598->frame & 0x3f)) {
        data_0213e598->sound = func_020d5880(0x116);
        return;
    }
    if (data_0213e598->state == 0 && data_0213e598->sound != -1) {
        func_020d54c8(data_0213e598->sound);
        data_0213e598->sound = -1;
    }
}
