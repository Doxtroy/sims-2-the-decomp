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

extern Game *data_0213e200;
extern u8 *data_0213e204;
extern u8 *data_0213e1fc;
extern const char data_021349c8[];
extern const u16 data_02124958[];
extern const u16 data_02124948[];
extern const u16 data_02124924[];
extern const Sprite data_02124928;
extern const Sprite data_02124930;
extern const Sprite data_02124940;

void func_02107d28(char *, const char *, s32);
s32 func_020f57ac(s32, s32);
s32 func_020d54a8(s32);
void func_020d50f0(s32);

static inline s32 ToInt(s32 v) {
    return v >> 12;
}

static inline void DrawTile(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213e1fc + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213e204 + i * 0x80 + x;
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
    u8 *src = data_0213e1fc + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213e204 + i * 0x80 + x;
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

void func_020a0e0c(void) {
    char buf[12];
    s32 i;
    s32 n;
    s32 m;
    s32 y;
    s32 x;
    s32 tile;

    func_02107d28(buf, data_021349c8, data_0213e200->score);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02124958[buf[i] - '0'], i * 8, 0);
    }
    func_02107d28(buf, data_021349c8, data_0213e200->best);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02124958[buf[i] - '0'], 0x58 + i * 8, 0);
    }
    DrawTile(data_02124948[0], 0, 8);
    DrawTile(data_02124948[1], 0x78, 8);
    DrawTile(data_02124948[2], 0, 0x78);
    DrawTile(data_02124948[3], 0x78, 0x78);
    for (n = 8; n < 0x78; n += 8) {
        DrawTile(data_02124948[4], n, 8);
        DrawTile(data_02124948[5], n, 0x78);
    }
    for (m = 0x10; m < 0x78; m += 8) {
        DrawTile(data_02124948[7], 0, m);
        DrawTile(data_02124948[6], 0x78, m);
    }
    tile = data_02124924[(data_0213e200->timer >> 3) & 1];
    for (y = 0x10; y < 0x78; y += 8) {
        for (x = 8; x < 0x78; x += 8) {
            DrawTile(tile, x, y);
        }
    }
    switch (data_0213e200->state) {
        case 0:
            DrawSprite(&data_02124928, (data_0213e200->frame >> 3) & 1, ToInt(data_0213e200->x), ToInt(data_0213e200->y));
            break;
        case 1:
            DrawSprite(&data_02124930, func_020f57ac(data_0213e200->frame >> 2, 3), ToInt(data_0213e200->x),
                       ToInt(data_0213e200->y));
            break;
        case 2:
            DrawSprite(&data_02124940, func_020f57ac(data_0213e200->frame >> 2, 3), ToInt(data_0213e200->x),
                       ToInt(data_0213e200->y));
            break;
    }
    if (data_0213e200->state != 0 && !(data_0213e200->frame & 0x3f)) {
        data_0213e200->sound = func_020d54a8(0x116);
        return;
    }
    if (data_0213e200->state == 0 && data_0213e200->sound != -1) {
        func_020d50f0(data_0213e200->sound);
        data_0213e200->sound = -1;
    }
}
