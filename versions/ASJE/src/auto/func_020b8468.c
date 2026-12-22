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

void func_0204630c(void *, s32, s32);
u8 *func_02051d18(s32, u8 *);
void func_020b7124(s32, s32, u8 *, s32);
void func_020b71e0(s32, s32, u8 *, s32);
void func_020b729c(void);
void func_020b78f8(void);
void func_020b7a28(void);
void func_020b7c44(void);
void func_020bbd20(u8 *, s32, u8 *, s32, s32);
extern u8 data_021264cc[];
extern u8 data_0212652c[];
extern u8 data_0212654c[][5];
extern u8 data_021265c0[][32];
extern u8 *data_0213e2f4;
extern u8 *data_0213f830;
extern Game *data_0213f834;

static inline void DrawNumber(u8 x, u8 y, u8 *s, u8 color) {
    s32 c;

    while ((c = *s) != 0) {
        if (c >= '0' && c <= '9') {
            func_020b7124(x, y, data_0212654c[c - '0'], color);
            x += 4;
        }
        s++;
    }
}

void func_020b8468(void) {
    u8 i;

    func_0204630c(data_0213f830, 0, 0x1000);
    if (data_0213f834->over != 0) {
        if (data_0213f834->cur[0].frame == 0) {
            data_0213f834->cur[0].frame = 1;
        } else {
            data_0213f834->cur[0].frame = 0;
        }
        func_020b71e0(0x28, 0x28, data_021265c0[data_0213f834->cur[0].frame], 3);
        func_020b71e0(0x28, 0x3C, data_0212652c, 2);
        func_020b71e0(0x28, 0x50, data_021264cc, 2);
        DrawNumber(0x48, 0x28, func_02051d18(0xA, data_0213f834->text0), 2);
        DrawNumber(0x48, 0x3C, func_02051d18(0x96, data_0213f834->text0), 2);
        DrawNumber(0x48, 0x50, func_02051d18(0x12C, data_0213f834->text1), 2);
    } else {
        func_020b7c44();
        func_020b729c();
        func_020b78f8();
        func_020b7a28();
        for (i = 0; i < 10; i++) {
            if (data_0213f834->cur[i].on != 0) {
                func_020b71e0(data_0213f834->cur[i].x, data_0213f834->cur[i].y, data_021265c0[data_0213f834->cur[i].frame], 3);
                data_0213f834->cur[i].frame++;
                if (data_0213f834->cur[i].frame >= 2) {
                    data_0213f834->cur[i].frame = 0;
                }
            }
        }
        if (data_0213f834->score >= *(u32 *) (data_0213e2f4 + 0x4684)) {
            *(u32 *) (data_0213e2f4 + 0x4684) = data_0213f834->score;
        }
    }
    func_020bbd20(data_0213f834->screen + 0x1A4, 1, data_0213f830, 0x1000, 0);
}
