/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    s32 Int() const {
        return v >> 12;
    }
};

struct Sprite {
    u16 *tiles;
    u8 w;
    u8 h;
};

/* Created by func_020b3ee8; func_020b55b0 updates it */
struct AimScreen {
    u8 *owner;
    s32 state;
    s32 anim;
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    Fx32 shotX;
    Fx32 shotY;
    Fx32 targetX;
    s32 map;
    Fx32 mapX;
    Fx32 mapY;
    s32 frame;
    s32 frameEnd;
    s32 level;
    s32 height;
    s32 shotHeight;
    s32 score;
    s32 best;
    s32 shots;
    u8 hits[5];
};

extern "C" {
extern AimScreen *data_0213f920;
extern u8 *data_0213f924;
extern u8 *data_0213f928;
extern const char data_02135018[];
extern const char data_02135020[];
extern const u16 data_02126110[];
extern const u16 data_02126094[];
extern const u16 data_021260c8[];
extern const u16 data_021260d4[];
extern const s32 data_0212616c[];
extern const Sprite data_02126098;
extern const Sprite data_021260a0;
extern const Sprite data_021260b0;
extern const Sprite data_021260b8;
extern const Sprite data_021260c0;
extern const Sprite data_02126138[];

void func_0210823c(char *buf, const char *fmt, s32 value);
u8 func_02052288(void);
void func_020b62e8(s32 tile, s32 x, s32 y);
void func_020b6210(s32 tile, s32 x, s32 y);
}

static inline s32 LevelIndex() {
    return data_0213f920->level - 1;
}

static inline void DrawTile(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213f928 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213f924 + i * 0x80 + x;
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
    u8 *src = data_0213f928 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213f924 + i * 0x80 + x;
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
            DrawTile(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

static inline void DrawSpriteClipped(const Sprite *s, s32 frame, s32 x, s32 y) {
    u16 *tiles = s->tiles + s->h * (frame * s->w);
    s32 i;
    s32 j;

    for (j = 0; j < s->h; j++) {
        for (i = 0; i < s->w; i++) {
            u32 idx = i + j * s->w;
            func_020b62e8(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

static inline void DrawSpriteClippedMasked(const Sprite *s, s32 x, s32 y) {
    u16 *tiles = s->tiles;
    s32 j;
    s32 i;

    for (j = 0; j < s->h; j++) {
        for (i = 0; i < s->w; i++) {
            u32 idx = i + j * s->w;
            func_020b6210(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

extern "C" void func_020b4078(void) {
    char buf[12];
    s32 i;

    func_0210823c(buf, data_02135018, data_0213f920->score);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02126110[buf[i] - '0'], i * 8, 0);
    }
    func_0210823c(buf, data_02135018, data_0213f920->best);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02126110[buf[i] - '0'], 0x58 + i * 8, 0);
    }
    for (i = 0; i < data_0213f920->shots; i++) {
        DrawTile(data_02126094[data_0213f920->hits[i]], 0x2c + i * 8, 0);
    }

    if (func_02052288() == 1) {
        DrawTile(0x60, 0, 8);
        DrawTile(0x61, 8, 8);
    } else {
        DrawTile(0x65, 0, 8);
        DrawTile(0x65, 8, 8);
    }
    DrawTile(0x66, 0x10, 8);
    if (data_0213f920->level > 9) {
        DrawTile(0x65, 0x18, 8);
    } else {
        DrawTile(data_02126110[data_0213f920->level], 0x18, 8);
    }

    if (func_02052288() == 1) {
        DrawTile(0x62, 0x2c, 8);
        DrawTile(0x63, 0x34, 8);
    } else {
        DrawTile(0x65, 0x2c, 8);
        DrawTile(0x65, 0x34, 8);
    }
    DrawTile(0x66, 0x3c, 8);
    func_0210823c(buf, data_02135020, data_0213f920->height);
    DrawTile(data_02126110[buf[0] - '0'], 0x44, 8);
    DrawTile(data_02126110[buf[1] - '0'], 0x4c, 8);

    if (func_02052288() == 1) {
        DrawTile(0x64, 0x60, 8);
        DrawTile(0x63, 0x68, 8);
    } else {
        DrawTile(0x65, 0x60, 8);
        DrawTile(0x65, 0x68, 8);
    }
    DrawTile(0x66, 0x70, 8);
    s32 speed = data_0212616c[LevelIndex()] + 1;
    DrawTile(data_02126110[speed], 0x78, 8);

    switch (data_0213f920->state) {
        case 2:
            DrawSpriteClipped(&data_02126098, data_0213f920->anim, data_0213f920->targetX.Int(), 0x70);
            break;
        case 4:
            if (data_0213f920->frame >= 6) {
                DrawSpriteClipped(&data_021260a0, 0, data_0213f920->targetX.Int(), 0x70);
            } else {
                DrawSpriteClipped(&data_021260c0, data_0213f920->anim, data_0213f920->targetX.Int(), 0x70);
            }
            break;
        case 5:
            if (data_0213f920->frame >= 6) {
                DrawSpriteClipped(&data_021260b0, 0, data_0213f920->targetX.Int(), 0x70);
            } else {
                DrawSpriteClipped(&data_021260c0, data_0213f920->anim, data_0213f920->targetX.Int(), 0x70);
            }
            break;
        default:
            DrawSpriteClipped(&data_021260c0, data_0213f920->anim, data_0213f920->targetX.Int(), 0x70);
            break;
    }

    DrawSprite(&data_021260b8, data_0213f920->anim, data_0213f920->x.Int(), data_0213f920->y.Int());

    switch (data_0213f920->state) {
        case 0:
            DrawTileMasked(0xb, data_0213f920->shotX.Int(), data_0213f920->shotY.Int());
            break;
        case 1:
            if (data_0213f920->frame >= 5) {
                data_0213f920->frame = 0;
            }
            DrawTileMasked(data_021260c8[data_0213f920->frame], data_0213f920->shotX.Int(), data_0213f920->shotY.Int());
            break;
        case 3:
        case 4:
        case 5:
            if (data_0213f920->frame >= 6) {
                DrawTileMasked(data_021260d4[5], data_0213f920->shotX.Int(), data_0213f920->shotY.Int());
            } else {
                DrawTileMasked(data_021260d4[data_0213f920->frame], data_0213f920->shotX.Int(), data_0213f920->shotY.Int());
            }
            break;
    }

    if (data_0213f920->map >= 0) {
        DrawSpriteClippedMasked(&data_02126138[data_0213f920->map], data_0213f920->mapX.Int(), data_0213f920->mapY.Int());
    }

    if (data_0213f920->frameEnd != 0) {
        data_0213f920->frame++;
    }
    data_0213f920->anim++;
    if (data_0213f920->anim >= 3) {
        data_0213f920->anim = 0;
    }
}
