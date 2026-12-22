/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s16 x;
    s16 y;
    u8 act;
    u8 pad;
} Ent;
typedef struct {
    u8 *obj;
    s16 px;
    s16 pv;
    s16 cnt;
    Ent e[16];
    s16 pad6a;
    s16 g6c;
    s16 g6e;
    s16 g70;
    s32 s74;
    s32 s78;
    s32 s7c;
    s32 s80;
    s32 s84;
    u8 pad88[0x10];
    u8 f98;
} G;
typedef struct {
    u16 h0;
    u16 h2;
} Keys;
extern G *data_0213e218;
extern Keys *data_0213996c;

void func_020a31fc(void) {
    u8 best;
    s16 max;
    u8 i;
    data_0213e218->g6c = data_0213e218->g6c + data_0213e218->g6e;
    if (data_0213e218->g6c < 0) {
        data_0213e218->g6c = 0;
        data_0213e218->g6e = 0;
    }
    if (data_0213e218->g6c > 0x70) {
        data_0213e218->g6c = 0x70;
        data_0213e218->g6e = 0;
    }
    if (data_0213e218->f98 == 0) {
        if (data_0213996c->h2 & 0x20) {
            data_0213e218->g6e -= 3;
        }
        if (data_0213996c->h2 & 0x10) {
            data_0213e218->g6e += 3;
        }
    } else {
        best = 0;
        max  = 0;
        for (i = 0; i < 16; i++) {
            if (data_0213e218->e[i].act != 0 && data_0213e218->e[i].y > max) {
                best = i;
                max  = data_0213e218->e[i].y;
            }
        }
        if (max != 0) {
            if (data_0213e218->e[best].x < data_0213e218->g6c + data_0213e218->g6e) {
                data_0213e218->g6e -= 3;
            } else if (data_0213e218->e[best].x > data_0213e218->g6c + data_0213e218->g6e) {
                data_0213e218->g6e += 3;
            }
        }
    }
    if (data_0213e218->g6e > 8) {
        data_0213e218->g6e = 8;
    }
    if (data_0213e218->g6e < -8) {
        data_0213e218->g6e = -8;
    }
    if (data_0213e218->g6e > 0) {
        data_0213e218->g6e--;
        if (data_0213e218->g6e < 0) {
            data_0213e218->g6e = 0;
        }
    } else if (data_0213e218->g6e < 0) {
        data_0213e218->g6e++;
        if (data_0213e218->g6e > 0) {
            data_0213e218->g6e = 0;
        }
    }
}
