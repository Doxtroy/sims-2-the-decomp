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

void func_02046398(void *, s32, s32);
u8 *func_02051fe0(s32, u8 *);
void func_020b6d20(s32, s32, u8 *, s32);
void func_020b6ddc(s32, s32, u8 *, s32);
void func_020b6e98(void);
void func_020b74f4(void);
void func_020b7624(void);
void func_020b7840(void);
void func_020bb91c(u8 *, s32, u8 *, s32, s32);
extern u8 data_02126134[];
extern u8 data_02126194[];
extern u8 data_021261b4[][5];
extern u8 data_02126228[][32];
extern u8 *data_0213df5c;
extern u8 *data_0213f498;
extern Game *data_0213f49c;

static inline void DrawNumber(u8 x, u8 y, u8 *s, u8 color) {
    s32 c;

    while ((c = *s) != 0) {
        if (c >= '0' && c <= '9') {
            func_020b6d20(x, y, data_021261b4[c - '0'], color);
            x += 4;
        }
        s++;
    }
}

void func_020b8064(void) {
    u8 i;

    func_02046398(data_0213f498, 0, 0x1000);
    if (data_0213f49c->over != 0) {
        if (data_0213f49c->cur[0].frame == 0) {
            data_0213f49c->cur[0].frame = 1;
        } else {
            data_0213f49c->cur[0].frame = 0;
        }
        func_020b6ddc(0x28, 0x28, data_02126228[data_0213f49c->cur[0].frame], 3);
        func_020b6ddc(0x28, 0x3C, data_02126194, 2);
        func_020b6ddc(0x28, 0x50, data_02126134, 2);
        DrawNumber(0x48, 0x28, func_02051fe0(0xA, data_0213f49c->text0), 2);
        DrawNumber(0x48, 0x3C, func_02051fe0(0x96, data_0213f49c->text0), 2);
        DrawNumber(0x48, 0x50, func_02051fe0(0x12C, data_0213f49c->text1), 2);
    } else {
        func_020b7840();
        func_020b6e98();
        func_020b74f4();
        func_020b7624();
        for (i = 0; i < 10; i++) {
            if (data_0213f49c->cur[i].on != 0) {
                func_020b6ddc(data_0213f49c->cur[i].x, data_0213f49c->cur[i].y, data_02126228[data_0213f49c->cur[i].frame], 3);
                data_0213f49c->cur[i].frame++;
                if (data_0213f49c->cur[i].frame >= 2) {
                    data_0213f49c->cur[i].frame = 0;
                }
            }
        }
        if (data_0213f49c->score >= *(u32 *) (data_0213df5c + 0x468c)) {
            *(u32 *) (data_0213df5c + 0x468c) = data_0213f49c->score;
        }
    }
    func_020bb91c(data_0213f49c->screen + 0x1A4, 1, data_0213f498, 0x1000, 0);
}
