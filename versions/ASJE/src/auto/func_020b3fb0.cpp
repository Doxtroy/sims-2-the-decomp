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

/* Created by func_020b3e20; func_020b54e8 updates it */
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
extern AimScreen *data_0213f7e0;
extern u8 *data_0213f7e4;
extern u8 *data_0213f7e8;
extern const char data_02134ed8[];
extern const char data_02134ee0[];
extern const u16 data_02125fd4[];
extern const u16 data_02125f58[];
extern const u16 data_02125f8c[];
extern const u16 data_02125f98[];
extern const s32 data_02126030[];
extern const Sprite data_02125f5c;
extern const Sprite data_02125f64;
extern const Sprite data_02125f74;
extern const Sprite data_02125f7c;
extern const Sprite data_02125f84;
extern const Sprite data_02125ffc[];

void func_02108100(char *buf, const char *fmt, s32 value);
u8 func_02052210(void);
void func_020b6220(s32 tile, s32 x, s32 y);
void func_020b6148(s32 tile, s32 x, s32 y);
}

static inline s32 LevelIndex() {
    return data_0213f7e0->level - 1;
}

static inline void DrawTile(s32 tile, s32 x, s32 y) {
    u8 *src = data_0213f7e8 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213f7e4 + i * 0x80 + x;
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
    u8 *src = data_0213f7e8 + tile * 0x40;
    s32 i;

    for (i = y; i < y + 8; i++) {
        u8 *dst = data_0213f7e4 + i * 0x80 + x;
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
            func_020b6220(tiles[idx], x + i * 8, y + j * 8);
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
            func_020b6148(tiles[idx], x + i * 8, y + j * 8);
        }
    }
}

extern "C" void func_020b3fb0(void) {
    char buf[12];
    s32 i;

    func_02108100(buf, data_02134ed8, data_0213f7e0->score);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02125fd4[buf[i] - '0'], i * 8, 0);
    }
    func_02108100(buf, data_02134ed8, data_0213f7e0->best);
    for (i = 0; i < 5; i++) {
        DrawTile(data_02125fd4[buf[i] - '0'], 0x58 + i * 8, 0);
    }
    for (i = 0; i < data_0213f7e0->shots; i++) {
        DrawTile(data_02125f58[data_0213f7e0->hits[i]], 0x2c + i * 8, 0);
    }

    if (func_02052210() == 1) {
        DrawTile(0x60, 0, 8);
        DrawTile(0x61, 8, 8);
    } else {
        DrawTile(0x65, 0, 8);
        DrawTile(0x65, 8, 8);
    }
    DrawTile(0x66, 0x10, 8);
    if (data_0213f7e0->level > 9) {
        DrawTile(0x65, 0x18, 8);
    } else {
        DrawTile(data_02125fd4[data_0213f7e0->level], 0x18, 8);
    }

    if (func_02052210() == 1) {
        DrawTile(0x62, 0x2c, 8);
        DrawTile(0x63, 0x34, 8);
    } else {
        DrawTile(0x65, 0x2c, 8);
        DrawTile(0x65, 0x34, 8);
    }
    DrawTile(0x66, 0x3c, 8);
    func_02108100(buf, data_02134ee0, data_0213f7e0->height);
    DrawTile(data_02125fd4[buf[0] - '0'], 0x44, 8);
    DrawTile(data_02125fd4[buf[1] - '0'], 0x4c, 8);

    if (func_02052210() == 1) {
        DrawTile(0x64, 0x60, 8);
        DrawTile(0x63, 0x68, 8);
    } else {
        DrawTile(0x65, 0x60, 8);
        DrawTile(0x65, 0x68, 8);
    }
    DrawTile(0x66, 0x70, 8);
    s32 speed = data_02126030[LevelIndex()] + 1;
    DrawTile(data_02125fd4[speed], 0x78, 8);

    switch (data_0213f7e0->state) {
        case 2:
            DrawSpriteClipped(&data_02125f5c, data_0213f7e0->anim, data_0213f7e0->targetX.Int(), 0x70);
            break;
        case 4:
            if (data_0213f7e0->frame >= 6) {
                DrawSpriteClipped(&data_02125f64, 0, data_0213f7e0->targetX.Int(), 0x70);
            } else {
                DrawSpriteClipped(&data_02125f84, data_0213f7e0->anim, data_0213f7e0->targetX.Int(), 0x70);
            }
            break;
        case 5:
            if (data_0213f7e0->frame >= 6) {
                DrawSpriteClipped(&data_02125f74, 0, data_0213f7e0->targetX.Int(), 0x70);
            } else {
                DrawSpriteClipped(&data_02125f84, data_0213f7e0->anim, data_0213f7e0->targetX.Int(), 0x70);
            }
            break;
        default:
            DrawSpriteClipped(&data_02125f84, data_0213f7e0->anim, data_0213f7e0->targetX.Int(), 0x70);
            break;
    }

    DrawSprite(&data_02125f7c, data_0213f7e0->anim, data_0213f7e0->x.Int(), data_0213f7e0->y.Int());

    switch (data_0213f7e0->state) {
        case 0:
            DrawTileMasked(0xb, data_0213f7e0->shotX.Int(), data_0213f7e0->shotY.Int());
            break;
        case 1:
            if (data_0213f7e0->frame >= 5) {
                data_0213f7e0->frame = 0;
            }
            DrawTileMasked(data_02125f8c[data_0213f7e0->frame], data_0213f7e0->shotX.Int(), data_0213f7e0->shotY.Int());
            break;
        case 3:
        case 4:
        case 5:
            if (data_0213f7e0->frame >= 6) {
                DrawTileMasked(data_02125f98[5], data_0213f7e0->shotX.Int(), data_0213f7e0->shotY.Int());
            } else {
                DrawTileMasked(data_02125f98[data_0213f7e0->frame], data_0213f7e0->shotX.Int(), data_0213f7e0->shotY.Int());
            }
            break;
    }

    if (data_0213f7e0->map >= 0) {
        DrawSpriteClippedMasked(&data_02125ffc[data_0213f7e0->map], data_0213f7e0->mapX.Int(), data_0213f7e0->mapY.Int());
    }

    if (data_0213f7e0->frameEnd != 0) {
        data_0213f7e0->frame++;
    }
    data_0213f7e0->anim++;
    if (data_0213f7e0->anim >= 3) {
        data_0213f7e0->anim = 0;
    }
}
