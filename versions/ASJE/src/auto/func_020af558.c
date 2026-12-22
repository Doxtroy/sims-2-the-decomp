/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e5c8;
extern u8 data_02125a68[4][2];
extern u8 data_02125a70[6][2];
extern u16 data_02125acc[];
extern u16 data_02125a8c[];
extern u8 *data_0213e2f4;
extern u8 **data_0213e5c4;
extern u8 data_02125aec[10][5];

void func_0204630c(void *, s32, s32);
void func_020ad890(s32, s32, s32, s32, u8);
void func_020adb00(s32, s32, u16 *, s32);
void func_020af038(void);
void func_020aea04(void);
u8 *func_02051d18(u32, u8 *);
void func_020ada44(s32, s32, u8 *, s32);
s32 func_020bbd20(u8 *, s32, u8 *, s32, u8);

void func_020af558(void) {
    u8 buf[16];
    s32 j;
    s32 y;
    s32 x;
    s32 i;
    u8 pos;
    u8 *s;
    u8 pos2;
    u8 *s2;
    s32 c;
    s32 c2;
    func_0204630c(data_0213e5c8, 0, 0x1000);
    for (i = 0; i < 4; i++) {
        func_020ad890(data_02125a68[i][0], data_02125a68[i][1], data_02125a68[(i + 1) & 3][0], data_02125a68[(i + 1) & 3][1],
                      2);
    }
    for (j = 0; j < 6; j++) {
        y = data_02125a70[j][1];
        x = data_02125a70[j][0];
        func_020adb00(x, y, data_02125acc, 2);
        func_020adb00(x, y, data_02125a8c, 0);
    }
    func_020af038();
    func_020aea04();
    if (*(u32 *) (data_0213e5c4 + 0xb0 / 4) > *(u32 *) (data_0213e2f4 + 0x4698)) {
        *(u32 *) (data_0213e2f4 + 0x4698) = *(u32 *) (data_0213e5c4 + 0xb0 / 4);
    }
    s   = func_02051d18(*(u32 *) (data_0213e5c4 + 0xb0 / 4), buf);
    pos = 0x20;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_020ada44(pos, 2, data_02125aec[c - '0'], 1);
            pos += 4;
        }
    }
    s2   = func_02051d18(*(u32 *) (data_0213e2f4 + 0x4698), buf);
    pos2 = 0x4c;
    for (c2 = *s2; c2 != 0; c2 = *++s2) {
        if (c2 >= '0' && c2 <= '9') {
            func_020ada44(pos2, 2, data_02125aec[c2 - '0'], 1);
            pos2 += 4;
        }
    }
    func_020bbd20(*data_0213e5c4 + 0x1a4, 1, data_0213e5c8, 0x1000, 0);
}
