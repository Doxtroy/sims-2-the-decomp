/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x;
    u8 y;
    u8 color;
    u8 alive;
} Brick;

typedef struct {
    Brick bricks[8][4];
    u32 score;
    u32 best;
    s16 padX;
    s8 padVel;
    u8 pad8b;
    s16 x;
    s16 y;
    s8 vx;
    s8 vy;
    u8 held;
    u8 pad93;
    u8 *owner;
    u8 demo;
} Game;

void func_020d516c(s32 id, u8 *pos);
extern Game *data_0213e1f8;

void func_0209e858(void) {
    s32 hit;
    u8 j;
    u8 i;

    if (data_0213e1f8->held != 0) {
        data_0213e1f8->x = data_0213e1f8->padX;
        return;
    }
    data_0213e1f8->x += data_0213e1f8->vx;
    data_0213e1f8->y += data_0213e1f8->vy;
    if (data_0213e1f8->x < 0) {
        data_0213e1f8->x = 0;
        data_0213e1f8->vx *= -1;
        func_020d516c(0x1f, data_0213e1f8->owner + 0x78);
    }
    if (data_0213e1f8->x > 0x70) {
        data_0213e1f8->x = 0x70;
        data_0213e1f8->vx *= -1;
        func_020d516c(0x1f, data_0213e1f8->owner + 0x78);
    }
    if (data_0213e1f8->y < 4) {
        data_0213e1f8->y = 4;
        data_0213e1f8->vy *= -1;
        func_020d516c(0x1f, data_0213e1f8->owner + 0x78);
    }
    if (data_0213e1f8->y > 0x7c) {
        data_0213e1f8->y    = 0x70;
        data_0213e1f8->vy   = 0;
        data_0213e1f8->vx   = 0;
        data_0213e1f8->held = 1;
        func_020d516c(0x20, data_0213e1f8->owner + 0x78);
    }
    if (data_0213e1f8->x + 8 >= data_0213e1f8->padX && data_0213e1f8->x + 8 <= data_0213e1f8->padX + 0x10 &&
        data_0213e1f8->y + 8 >= 0x78) {
        func_020d516c(0x2a, data_0213e1f8->owner + 0x78);
        data_0213e1f8->vy *= -1;
        if (data_0213e1f8->vy > 0) {
            data_0213e1f8->vy *= -1;
        }
        data_0213e1f8->y = 0x70;
        data_0213e1f8->vx += data_0213e1f8->padVel / 2;
    }
    hit = 0;
    for (j = 0; j < 8; j++) {
        for (i = 0; i < 4; i++) {
            if (data_0213e1f8->bricks[j][i].alive != 0 && data_0213e1f8->x + 0xc > data_0213e1f8->bricks[j][i].x &&
                data_0213e1f8->x + 4 < data_0213e1f8->bricks[j][i].x + 0x10 &&
                data_0213e1f8->y + 8 > data_0213e1f8->bricks[j][i].y && data_0213e1f8->y < data_0213e1f8->bricks[j][i].y + 8) {
                func_020d516c(0x28, data_0213e1f8->owner + 0x78);
                if (hit == 0) {
                    data_0213e1f8->vy *= -1;
                    hit = 1;
                }
                data_0213e1f8->bricks[j][i].alive = 0;
                if (data_0213e1f8->demo == 0) {
                    data_0213e1f8->score++;
                    if (data_0213e1f8->score >= data_0213e1f8->best) {
                        data_0213e1f8->best = data_0213e1f8->score;
                    }
                }
            }
        }
    }
}
