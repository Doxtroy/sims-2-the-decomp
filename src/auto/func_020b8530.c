/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s8 frame;
    u8 x;
    u8 y;
    u8 pad3[2];
    u8 on;
} Cursor;

typedef struct {
    u8 pad0[4];
    u8 *screen;
    u8 pad8[0x20];
    u32 score;
    u8 pad2C[4];
    Cursor cur[10];
    u8 text0[0x10];
    u8 text1[0x10];
    u8 over;
} Game;

void func_02046384(void *, s32, s32);
u8 *func_02051d90(s32, u8 *);
void func_020b71ec(s32, s32, u8 *, s32);
void func_020b72a8(s32, s32, u8 *, s32);
void func_020b7364(void);
void func_020b79c0(void);
void func_020b7af0(void);
void func_020b7d0c(void);
void func_020bbde8(u8 *, s32, u8 *, s32, s32);
extern u8 data_02126608[];
extern u8 data_02126668[];
extern u8 data_02126688[][5];
extern u8 data_021266fc[][32];
extern u8 *data_0213e434;
extern u8 *data_0213f970;
extern Game *data_0213f974;

static inline void DrawNumber(u8 x, u8 y, u8 *s, u8 color) {
    s32 c;

    while ((c = *s) != 0) {
        if (c >= '0' && c <= '9') {
            func_020b71ec(x, y, data_02126688[c - '0'], color);
            x += 4;
        }
        s++;
    }
}

void func_020b8530(void) {
    u8 i;

    func_02046384(data_0213f970, 0, 0x1000);
    if (data_0213f974->over != 0) {
        if (data_0213f974->cur[0].frame == 0) {
            data_0213f974->cur[0].frame = 1;
        } else {
            data_0213f974->cur[0].frame = 0;
        }
        func_020b72a8(0x28, 0x28, data_021266fc[data_0213f974->cur[0].frame], 3);
        func_020b72a8(0x28, 0x3C, data_02126668, 2);
        func_020b72a8(0x28, 0x50, data_02126608, 2);
        DrawNumber(0x48, 0x28, func_02051d90(0xA, data_0213f974->text0), 2);
        DrawNumber(0x48, 0x3C, func_02051d90(0x96, data_0213f974->text0), 2);
        DrawNumber(0x48, 0x50, func_02051d90(0x12C, data_0213f974->text1), 2);
    } else {
        func_020b7d0c();
        func_020b7364();
        func_020b79c0();
        func_020b7af0();
        for (i = 0; i < 10; i++) {
            if (data_0213f974->cur[i].on != 0) {
                func_020b72a8(data_0213f974->cur[i].x, data_0213f974->cur[i].y, data_021266fc[data_0213f974->cur[i].frame], 3);
                data_0213f974->cur[i].frame++;
                if (data_0213f974->cur[i].frame >= 2) {
                    data_0213f974->cur[i].frame = 0;
                }
            }
        }
        if (data_0213f974->score >= *(u32 *) (data_0213e434 + 0x4684)) {
            *(u32 *) (data_0213e434 + 0x4684) = data_0213f974->score;
        }
    }
    func_020bbde8(data_0213f974->screen + 0x1A4, 1, data_0213f970, 0x1000, 0);
}
