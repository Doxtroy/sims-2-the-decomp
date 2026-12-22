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
    u8 text[0x10];
    u8 f98;
} G;

void func_02046384(void *, s32, s32);
u8 *func_02051d90(s32, u8 *);
void func_020a2cb4(u8, u8, u8 *, u8);
void func_020a2d70(u8, u8, u16 *, u8);
void func_020a2e2c(void);
void func_020a33ec(void);
void func_020bbde8(u8 *, s32, u8 *, s32, s32);
extern u16 data_0212506c[];
extern u8 data_0212508c[][5];
extern u16 data_021250c0[];
extern u16 data_021250e0[];
extern u16 data_02125100[];
extern u16 data_02125120[];
extern u16 data_02125140[];
extern u16 data_02125160[];
extern u16 data_02125180[];
extern u16 data_021251a0[];
extern u8 *data_0213e434;
extern u8 *data_0213e6ec;
extern G *data_0213e6f0;

void func_020a361c(void) {
    u8 i;
    u8 j;
    u8 k;
    u8 n;
    u8 x;
    u8 *s;
    u8 x2;
    u8 *s2;
    s32 c;

    func_02046384(data_0213e6ec, 0, 0x1000);
    func_020a2e2c();
    func_020a33ec();
    for (i = 0; i < 8; i++) {
        for (j = 2; j < 8; j++) {
            func_020a2d70(i * 16, j * 16, data_0212506c, 1);
        }
    }
    func_020a2d70(data_0213e6f0->px, 0x10, data_021250c0, 2);
    func_020a2d70(data_0213e6f0->px, 0x10, data_021250e0, 3);
    for (k = 0; k < 16; k++) {
        if (data_0213e6f0->e[k].act != 0) {
            if (data_0213e6f0->s78 > 0) {
                func_020a2d70(data_0213e6f0->e[k].x, data_0213e6f0->e[k].y, data_02125140, 3);
                func_020a2d70(data_0213e6f0->e[k].x, data_0213e6f0->e[k].y, data_02125160, 2);
            } else {
                func_020a2d70(data_0213e6f0->e[k].x, data_0213e6f0->e[k].y, data_02125100, 3);
                func_020a2d70(data_0213e6f0->e[k].x, data_0213e6f0->e[k].y, data_02125120, 2);
            }
        }
    }
    for (n = 0; n < data_0213e6f0->g70; n++) {
        func_020a2d70(data_0213e6f0->g6c, n * 8 + 0x60, data_02125180, 2);
        func_020a2d70(data_0213e6f0->g6c, n * 8 + 0x60, data_021251a0, 0);
    }
    s = func_02051d90(data_0213e6f0->s74, data_0213e6f0->text);
    x = 2;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_020a2cb4(x, 2, data_0212508c[c - '0'], 2);
            x += 4;
        }
    }
    s2 = func_02051d90(data_0213e6f0->s84, data_0213e6f0->text);
    x2 = 0x40;
    for (c = *s2; c != 0; c = *++s2) {
        if (c >= '0' && c <= '9') {
            func_020a2cb4(x2, 2, data_0212508c[c - '0'], 2);
            x2 += 4;
        }
    }
    if (data_0213e6f0->s84 >= *(s32 *) (data_0213e434 + 0x4694)) {
        *(s32 *) (data_0213e434 + 0x4694) = data_0213e6f0->s84;
    }
    func_020bbde8(data_0213e6f0->obj + 0x1a4, 1, data_0213e6ec, 0x1000, 0);
}
