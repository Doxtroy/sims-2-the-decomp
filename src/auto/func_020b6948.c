/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 b[32];
} E32;
typedef struct {
    u8 b[5];
} E5;

u8 *func_02051d90(s32, u8 *);
void func_020b63b0(s32, s32, E5 *, s32);
void func_020b644c(s32, s32, void *, s32);
extern u8 data_0212624c[];
extern E5 data_0212626c[];
extern E32 data_021262a0[];
extern E32 data_021262e0[];
extern E32 data_02126320[];
extern E32 data_02126360[];
extern E32 data_021263e0[];
extern E32 data_021265c0[];
extern u8 *data_0213f968;

void func_020b6948(void) {
    u8 x;
    s32 i;
    s32 c;
    u8 *p;
    u8 y;
    s32 d;
    u8 *q;

    if (*(s32 *) (data_0213f968 + 0x44) < 10) {
        func_020b644c(0x38, 0x38, &data_02126360[*(s32 *) (data_0213f968 + 0x40)], 2);
        func_020b644c(0x2C, 0x44, &data_021262a0[*(s32 *) (data_0213f968 + 0x40) % 2], 1);
    } else if (*(s32 *) (data_0213f968 + 0x44) < 20) {
        func_020b644c(0x38, 0x38, &data_02126360[0], 2);
        func_020b644c(0x28, 0x4C, &data_021262e0[*(s32 *) (data_0213f968 + 0x40) % 2], 1);
    } else if (*(s32 *) (data_0213f968 + 0x44) >= 20) {
        func_020b644c(0x38, 0x38, &data_02126360[3 - *(s32 *) (data_0213f968 + 0x40)], 2);
        func_020b644c(0x28, 0x50, &data_02126320[*(s32 *) (data_0213f968 + 0x40) % 2], 1);
    }
    for (i = 0; i < 0x80; i += 0x10) {
        func_020b644c((u8) i, (u8) (0x80 - i), data_0212624c, 1);
    }
    if (*(s32 *) (data_0213f968 + 8) >= 0x10) {
        func_020b644c(0x10, 0xA, data_021265c0, 3);
        func_020b644c(0x1F, 0xA, &data_021263e0[*(s32 *) (data_0213f968 + 8) - 0x10], 3);
    } else {
        func_020b644c(0xF, 0xA, &data_021263e0[*(s32 *) (data_0213f968 + 8)], 3);
    }
    p = func_02051d90(*(s32 *) (data_0213f968 + 0x20), data_0213f968 + 0x24);
    c = *p;
    x = 2;
    if (c != 0) {
        do {
            if (c >= 0x30 && c <= 0x39) {
                func_020b63b0(x, 2, &data_0212626c[c - 0x30], 1);
                x = x + 4;
            }
            c = *++p;
        } while (c != 0);
    }
    q = func_02051d90(*(s32 *) (data_0213f968 + 0x1C), data_0213f968 + 0x24);
    y = 0x4B;
    d = *q;
    if (d == 0) {
        return;
    }
    do {
        if (d >= 0x30 && d <= 0x39) {
            func_020b63b0(y, 2, &data_0212626c[d - 0x30], 1);
            y = y + 4;
        }
        d = *++q;
    } while (d != 0);
}
