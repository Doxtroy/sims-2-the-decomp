/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e230;
extern u8 data_021256d0[4][2];
extern u8 data_021256d8[6][2];
extern u16 data_02125734[];
extern u16 data_021256f4[];
extern u8 *data_0213df5c;
extern u8 **data_0213e22c;
extern u8 data_02125754[10][5];

void func_02046398(void *, s32, s32);
void func_020ad7a8(s32, s32, s32, s32, u8);
void func_020ada18(s32, s32, u16 *, s32);
void func_020aef50(void);
void func_020ae91c(void);
u8 *func_02051fe0(u32, u8 *);
void func_020ad95c(s32, s32, u8 *, s32);
s32 func_020bb91c(u8 *, s32, u8 *, s32, u8);

void func_020af470(void) {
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
    func_02046398(data_0213e230, 0, 0x1000);
    for (i = 0; i < 4; i++) {
        func_020ad7a8(data_021256d0[i][0], data_021256d0[i][1], data_021256d0[(i + 1) & 3][0], data_021256d0[(i + 1) & 3][1],
                      2);
    }
    for (j = 0; j < 6; j++) {
        y = data_021256d8[j][1];
        x = data_021256d8[j][0];
        func_020ada18(x, y, data_02125734, 2);
        func_020ada18(x, y, data_021256f4, 0);
    }
    func_020aef50();
    func_020ae91c();
    if (*(u32 *) (data_0213e22c + 0xb0 / 4) > *(u32 *) (data_0213df5c + 0x46a0)) {
        *(u32 *) (data_0213df5c + 0x46a0) = *(u32 *) (data_0213e22c + 0xb0 / 4);
    }
    s   = func_02051fe0(*(u32 *) (data_0213e22c + 0xb0 / 4), buf);
    pos = 0x20;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_020ad95c(pos, 2, data_02125754[c - '0'], 1);
            pos += 4;
        }
    }
    s2   = func_02051fe0(*(u32 *) (data_0213df5c + 0x46a0), buf);
    pos2 = 0x4c;
    for (c2 = *s2; c2 != 0; c2 = *++s2) {
        if (c2 >= '0' && c2 <= '9') {
            func_020ad95c(pos2, 2, data_02125754[c2 - '0'], 1);
            pos2 += 4;
        }
    }
    func_020bb91c(*data_0213e22c + 0x1a4, 1, data_0213e230, 0x1000, 0);
}
