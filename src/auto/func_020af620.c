/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e708;
extern u8 data_02125ba4[4][2];
extern u8 data_02125bac[6][2];
extern u16 data_02125c08[];
extern u16 data_02125bc8[];
extern u8 *data_0213e434;
extern u8 **data_0213e704;
extern u8 data_02125c28[10][5];

void func_02046384(void *, s32, s32);
void func_020ad958(s32, s32, s32, s32, u8);
void func_020adbc8(s32, s32, u16 *, s32);
void func_020af100(void);
void func_020aeacc(void);
u8 *func_02051d90(u32, u8 *);
void func_020adb0c(s32, s32, u8 *, s32);
s32 func_020bbde8(u8 *, s32, u8 *, s32, u8);

void func_020af620(void) {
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
    func_02046384(data_0213e708, 0, 0x1000);
    for (i = 0; i < 4; i++) {
        func_020ad958(data_02125ba4[i][0], data_02125ba4[i][1], data_02125ba4[(i + 1) & 3][0], data_02125ba4[(i + 1) & 3][1],
                      2);
    }
    for (j = 0; j < 6; j++) {
        y = data_02125bac[j][1];
        x = data_02125bac[j][0];
        func_020adbc8(x, y, data_02125c08, 2);
        func_020adbc8(x, y, data_02125bc8, 0);
    }
    func_020af100();
    func_020aeacc();
    if (*(u32 *) (data_0213e704 + 0xb0 / 4) > *(u32 *) (data_0213e434 + 0x4698)) {
        *(u32 *) (data_0213e434 + 0x4698) = *(u32 *) (data_0213e704 + 0xb0 / 4);
    }
    s   = func_02051d90(*(u32 *) (data_0213e704 + 0xb0 / 4), buf);
    pos = 0x20;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_020adb0c(pos, 2, data_02125c28[c - '0'], 1);
            pos += 4;
        }
    }
    s2   = func_02051d90(*(u32 *) (data_0213e434 + 0x4698), buf);
    pos2 = 0x4c;
    for (c2 = *s2; c2 != 0; c2 = *++s2) {
        if (c2 >= '0' && c2 <= '9') {
            func_020adb0c(pos2, 2, data_02125c28[c2 - '0'], 1);
            pos2 += 4;
        }
    }
    func_020bbde8(*data_0213e704 + 0x1a4, 1, data_0213e708, 0x1000, 0);
}
