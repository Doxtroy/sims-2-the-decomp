/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_01ffabc8(u8 *, s32, s32);
void func_02048090(u8 *, s32, s32, s32, s32, s32);
s32 func_0204c8b0(s32);
u8 *func_0208af70(s32);
s32 func_020521e0(s32);
void func_02050a3c(s32);
void func_020586a4(u8 *, s32, s32, s32, s32, s32);
void func_02077f24(u8 *, s32);
extern u8 *data_02139e64;
extern u8 *data_0213e440;
extern u8 *data_0213e2f4;
extern s32 data_02122810[];

static inline void Close(void) {
    func_01ffabc8(*(u8 **) (data_0213e440 + 0xf8) + 0xe0, 8, 0);
    func_02048090(data_02139e64, 0xc, 1, 0, 0, 0);
}

void func_02088808(u8 *o) {
    u8 *g;
    u8 c;

    g = data_02139e64;
    if (*(s32 *) (g + 0x14) == 3) {
        c       = g[0x19];
        g[0x19] = 0;
        if (c != 0) {
            Close();
            return;
        }
    }
    if (*(s32 *) (o + 0x70) == 1) {
        if ((*(u32 *) (*(u8 **) (o + 0x64) + 4) & 0x400000) == 0x400000) {
            Close();
        }
        return;
    }
    if (*(s32 *) (o + 0x70) != 2) {
        return;
    }
    if ((*(u32 *) (*(u8 **) (o + 0x68) + 4) & 0x400000) != 0x400000) {
        return;
    }
    g       = data_02139e64;
    c       = g[0x19];
    g[0x19] = 0;
    if (c == 0) {
        return;
    }
    g = data_02139e64;
    switch (*(s32 *) (g + 0x14)) {
        case 0:
            if (*(s32 *) (g + 0xc) == 0) {
                *(s32 *) (o + 0x70) = 0;
                return;
            }
            if (func_0204c8b0(0x32) != 0) {
                func_02050a3c(func_020521e0(*(u16 *) (func_0208af70(data_02122810[*(s32 *) (o + 0x6c)]) + 8)));
                func_020586a4(data_02139e64, 0x984, -1, 0, 1, 1);
            } else {
                func_020586a4(data_02139e64, 0x985, -1, 0, 2, 1);
            }
            func_02077f24(data_0213e2f4 + 0x21dc, data_02122810[*(s32 *) (o + 0x6c)]);
            return;
        case 1:
            Close();
            return;
        case 2:
            func_02048090(g, 0xc, 1, 1, 7, 0xe);
            break;
    }
}
