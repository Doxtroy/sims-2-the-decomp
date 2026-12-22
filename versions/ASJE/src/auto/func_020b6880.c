/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 b[32];
} E32;
typedef struct {
    u8 b[5];
} E5;

u8 *func_02051d18(s32, u8 *);
void func_020b62e8(s32, s32, E5 *, s32);
void func_020b6384(s32, s32, void *, s32);
extern u8 data_02126110[];
extern E5 data_02126130[];
extern E32 data_02126164[];
extern E32 data_021261a4[];
extern E32 data_021261e4[];
extern E32 data_02126224[];
extern E32 data_021262a4[];
extern E32 data_02126484[];
extern u8 *data_0213f828;

void func_020b6880(void) {
    u8 x;
    s32 i;
    s32 c;
    u8 *p;
    u8 y;
    s32 d;
    u8 *q;

    if (*(s32 *) (data_0213f828 + 0x44) < 10) {
        func_020b6384(0x38, 0x38, &data_02126224[*(s32 *) (data_0213f828 + 0x40)], 2);
        func_020b6384(0x2C, 0x44, &data_02126164[*(s32 *) (data_0213f828 + 0x40) % 2], 1);
    } else if (*(s32 *) (data_0213f828 + 0x44) < 20) {
        func_020b6384(0x38, 0x38, &data_02126224[0], 2);
        func_020b6384(0x28, 0x4C, &data_021261a4[*(s32 *) (data_0213f828 + 0x40) % 2], 1);
    } else if (*(s32 *) (data_0213f828 + 0x44) >= 20) {
        func_020b6384(0x38, 0x38, &data_02126224[3 - *(s32 *) (data_0213f828 + 0x40)], 2);
        func_020b6384(0x28, 0x50, &data_021261e4[*(s32 *) (data_0213f828 + 0x40) % 2], 1);
    }
    for (i = 0; i < 0x80; i += 0x10) {
        func_020b6384((u8) i, (u8) (0x80 - i), data_02126110, 1);
    }
    if (*(s32 *) (data_0213f828 + 8) >= 0x10) {
        func_020b6384(0x10, 0xA, data_02126484, 3);
        func_020b6384(0x1F, 0xA, &data_021262a4[*(s32 *) (data_0213f828 + 8) - 0x10], 3);
    } else {
        func_020b6384(0xF, 0xA, &data_021262a4[*(s32 *) (data_0213f828 + 8)], 3);
    }
    p = func_02051d18(*(s32 *) (data_0213f828 + 0x20), data_0213f828 + 0x24);
    c = *p;
    x = 2;
    if (c != 0) {
        do {
            if (c >= 0x30 && c <= 0x39) {
                func_020b62e8(x, 2, &data_02126130[c - 0x30], 1);
                x = x + 4;
            }
            c = *++p;
        } while (c != 0);
    }
    q = func_02051d18(*(s32 *) (data_0213f828 + 0x1C), data_0213f828 + 0x24);
    y = 0x4B;
    d = *q;
    if (d == 0) {
        return;
    }
    do {
        if (d >= 0x30 && d <= 0x39) {
            func_020b62e8(y, 2, &data_02126130[d - 0x30], 1);
            y = y + 4;
        }
        d = *++q;
    } while (d != 0);
}
