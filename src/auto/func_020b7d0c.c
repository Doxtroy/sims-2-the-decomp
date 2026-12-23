/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s8 x;
    s8 y;
    s8 dx;
    s8 dy;
    u8 on;
} Shot;

typedef struct {
    u8 level;
    u8 pad1[3];
    u8 *screen;
    s8 frame;
    s8 rx;
    s8 ry;
    s8 x;
    s8 y;
    s8 dx;
    s8 dy;
    Shot shots[4];
    u8 pad23;
    u32 score;
    u32 best;
    s8 lives;
    u8 key;
} Game;

typedef struct {
    u16 f0;
    u16 held;
    u16 f4;
    u16 pressed;
} Pad;

extern Game *data_0213f974;
extern u8 data_0212673c[][4][4][8][8];
extern Pad *data_02139e8c;
void func_020b7890(void);
s32 func_020d5680(s32, u8 *);

/* Moves the player: picks up the key (tile 3), opens the door (tile 4), walks with the pad, changes room at the edges,
   stops at the walls (tile 1), fires a shot with B and moves the four shots. */
void func_020b7d0c(void) {
    s8 dx = 0;
    s8 dy = 0;
    s8 ox = data_0213f974->x;
    s8 oy = data_0213f974->y;
    u8 x1 = (ox + 16) / 16;
    u8 y1 = (oy + 16) / 16;
    u8 x0 = ox / 16;
    u8 y0 = oy / 16;
    u8 i;
    u8 j;
    u8 k;

    if (data_0213f974->key == 0) {
        if (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y0][x0] == 3 ||
            data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y0][x1] == 3 ||
            data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y1][x0] == 3 ||
            data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y1][x1] == 3) {
            data_0213f974->score += 150;
            if (data_0213f974->score > data_0213f974->best) {
                data_0213f974->best = data_0213f974->score;
            }
            data_0213f974->key = 1;
        }
    }
    if (data_0213f974->key != 0) {
        if (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y0][x0] == 4 ||
            data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y0][x1] == 4 ||
            data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y1][x0] == 4 ||
            data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][y1][x1] == 4) {
            data_0213f974->score += 300;
            if (data_0213f974->score > data_0213f974->best) {
                data_0213f974->best = data_0213f974->score;
            }
            data_0213f974->level++;
            if (data_0213f974->level >= 4) {
                data_0213f974->level = 0;
            }
            data_0213f974->rx    = 0;
            data_0213f974->ry    = 0;
            data_0213f974->x     = 0x10;
            data_0213f974->y     = 0x10;
            data_0213f974->dx    = 1;
            data_0213f974->dy    = 0;
            data_0213f974->lives = 10;
            data_0213f974->frame = 0;
            data_0213f974->key   = 0;
            for (i = 0; i < 4; i++) {
                data_0213f974->shots[i].on = 0;
            }
            func_020b7890();
            return;
        }
    }
    if (data_02139e8c->held & 0x10) {
        data_0213f974->x += 4;
        dx = 1;
    } else if (data_02139e8c->held & 0x20) {
        data_0213f974->x -= 4;
        dx = -1;
    }
    if (data_02139e8c->held & 0x80) {
        data_0213f974->y += 4;
        dy = 1;
    } else if (data_02139e8c->held & 0x40) {
        data_0213f974->y -= 4;
        dy = -1;
    }
    if (data_0213f974->x + 15 >= 0x80) {
        data_0213f974->y = oy;
        data_0213f974->rx++;
        data_0213f974->x = 0;
        func_020b7890();
        for (i = 0; i < 4; i++) {
            data_0213f974->shots[i].on = 0;
        }
        return;
    }
    if (data_0213f974->x < 0) {
        data_0213f974->y = oy;
        data_0213f974->rx--;
        data_0213f974->x = 0x70;
        func_020b7890();
        for (i = 0; i < 4; i++) {
            data_0213f974->shots[i].on = 0;
        }
        return;
    }
    if (data_0213f974->y + 15 >= 0x80) {
        data_0213f974->x = ox;
        data_0213f974->ry++;
        data_0213f974->y = 0;
        func_020b7890();
        for (i = 0; i < 4; i++) {
            data_0213f974->shots[i].on = 0;
        }
        return;
    }
    if (data_0213f974->y < 0) {
        data_0213f974->x = ox;
        data_0213f974->ry--;
        data_0213f974->y = 0x70;
        func_020b7890();
        for (i = 0; i < 4; i++) {
            data_0213f974->shots[i].on = 0;
        }
        return;
    }
    if (dx == 1 && (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->y / 16]
                                 [(data_0213f974->x + 15) / 16] == 1 ||
                    data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][(data_0213f974->y + 15) / 16]
                                 [(data_0213f974->x + 15) / 16] == 1)) {
        data_0213f974->x = ox;
    } else if (dx == -1 && (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->y / 16]
                                         [data_0213f974->x / 16] == 1 ||
                            data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx]
                                         [(data_0213f974->y + 15) / 16][data_0213f974->x / 16] == 1)) {
        data_0213f974->x = ox;
    }
    if (dy == -1 && (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->y / 16]
                                  [(data_0213f974->x + 15) / 16] == 1 ||
                     data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx][data_0213f974->y / 16]
                                  [data_0213f974->x / 16] == 1)) {
        data_0213f974->y = oy;
    } else if (dy == 1 && (data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx]
                                        [(data_0213f974->y + 15) / 16][(data_0213f974->x + 15) / 16] == 1 ||
                           data_0212673c[data_0213f974->level][data_0213f974->ry][data_0213f974->rx]
                                        [(data_0213f974->y + 15) / 16][data_0213f974->x / 16] == 1)) {
        data_0213f974->y = oy;
    }
    if (dx != 0 || dy != 0) {
        data_0213f974->dx = dx;
        data_0213f974->dy = dy;
    }
    if (data_02139e8c->pressed & 2) {
        for (j = 0; j < 4; j++) {
            if (data_0213f974->shots[j].on == 0) {
                func_020d5680(0x27, data_0213f974->screen + 0x78);
                data_0213f974->shots[j].on = 1;
                data_0213f974->shots[j].x  = data_0213f974->x;
                data_0213f974->shots[j].y  = data_0213f974->y;
                data_0213f974->shots[j].dx = data_0213f974->dx << 3;
                data_0213f974->shots[j].dy = data_0213f974->dy << 3;
                break;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        if (data_0213f974->shots[k].on != 0) {
            data_0213f974->shots[k].on = 1;
            data_0213f974->shots[k].x += data_0213f974->shots[k].dx;
            data_0213f974->shots[k].y += data_0213f974->shots[k].dy;
            if (data_0213f974->shots[k].x < 0 || data_0213f974->shots[k].x > 0x80) {
                data_0213f974->shots[k].on = 0;
            }
            if (data_0213f974->shots[k].y < 0 || data_0213f974->shots[k].y > 0x80) {
                data_0213f974->shots[k].on = 0;
            }
        }
    }
}
