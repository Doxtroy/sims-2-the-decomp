/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y, type, state;
} Ent;

typedef struct {
    u8 x, y, type;
} Shot;

typedef struct {
    Ent ents[29];
    Shot shots[16];
    Ent player;
    u8 *sound;
    u8 padAC[0xbc - 0xac];
    s32 score;
    u8 c0;
    u8 over;
    u8 c2;
    u8 left;
    u8 drop;
    u8 timer;
    u8 period;
    s8 dir;
    u8 turned;
    u8 frame[5];
    u8 frameTimer[5];
    s8 frameDir[5];
    s8 ufoDir;
    u8 d9;
} Game;

extern Game *data_0213e458;
extern const u8 data_021246d4[];

s32 func_0204c9f8(s32);
void func_020d5544(s32, void *);

static inline void Shoot(Ent *e, u8 type) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (data_0213e458->shots[i].type == 4) {
            Shot *s = &data_0213e458->shots[i];
            s->type = type;
            s->x    = e->x + 4;
            s->y    = e->y + 8;
            func_020d5544(0x2b, data_0213e458->sound + 0x78);
            break;
        }
    }
}

void func_0209bc3c(void) {
    s32 move = 0;
    s32 fall = 0;
    s32 i;
    s32 r;
    s32 c;
    s32 hit;
    s32 row;
    s32 col;
    s32 step;
    Ent *a;
    Ent *p;
    Ent *ufo;

    data_0213e458->period = data_0213e458->left * 7 / 28 + 1;
    for (i = 0; i < 5; i++) {
        data_0213e458->frameTimer[i]--;
        if (data_0213e458->frameTimer[i] == 0) {
            data_0213e458->frameTimer[i] = data_021246d4[i];
            data_0213e458->frame[i] += data_0213e458->frameDir[i];
            if (data_0213e458->frame[i] == 0 || data_0213e458->frame[i] >= 2) {
                data_0213e458->frameDir[i] = -data_0213e458->frameDir[i];
            }
        }
    }
    if (data_0213e458->drop != 0) {
        data_0213e458->drop--;
        if (data_0213e458->drop == 4) {
            fall               = 1;
            data_0213e458->dir = -data_0213e458->dir;
            func_020d5544(0x2a, data_0213e458->sound + 0x78);
            for (r = 3; r >= 0; r--) {
                for (c = 0; c < 7; c++) {
                    if (data_0213e458->ents[r * 7 + c].y >= 0x60) {
                        data_0213e458->over = 1;
                        r                   = -1;
                        c                   = 8;
                    }
                }
            }
        }
    } else {
        data_0213e458->timer--;
        if (data_0213e458->timer == 0) {
            hit                  = 0;
            data_0213e458->timer = data_0213e458->period;
            if (data_0213e458->dir < 0) {
                col  = 0;
                step = 1;
            } else {
                col  = 6;
                step = -1;
            }
            for (; col >= 0 && col < 7; col += step) {
                for (row = 0; row < 4; row++) {
                    a = &data_0213e458->ents[row * 7 + col];
                    if (a->type < 4) {
                        row = 5;
                        col = 8;
                        if (a->x <= 2 || a->x >= 0x72) {
                            hit = 1;
                        }
                    }
                }
            }
            if (hit && data_0213e458->turned == 0) {
                data_0213e458->drop   = 8;
                data_0213e458->turned = 1;
            } else {
                data_0213e458->turned = 0;
                move                  = 1;
            }
        }
    }
    for (i = 0; i < 29; i++) {
        p = &data_0213e458->ents[i];
        if (p->type == 6) {
            p->state--;
            if (p->state == 0) {
                p->type = 5;
            }
        } else if (p->type < 4) {
            if (func_0204c9f8(700) == 0) {
                if (func_0204c9f8(10) == 0) {
                    Shoot(p, func_0204c9f8(1) + 1);
                } else {
                    Shoot(p, 0);
                }
            }
            if (move) {
                p->x += data_0213e458->dir;
            }
            if (fall) {
                p->y += 12;
            }
        }
    }
    ufo = &data_0213e458->ents[28];
    if (ufo->type < 5) {
        if (ufo->x < -data_0213e458->ufoDir || ufo->x + data_0213e458->ufoDir >= 0x70) {
            ufo->type = 5;
        } else {
            ufo->x += data_0213e458->ufoDir;
        }
    }
}
