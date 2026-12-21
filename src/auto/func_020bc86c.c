/* compiler: 1.2/sp2p3 -O4,s */
#include "m2c.h"

extern void func_020eeb24(s32, u16);
extern void func_020eeb38(s32, s16, s16, s16);

typedef struct Func020bc86cLight {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u16 unk_0C;
    u8 unk_0E;
    u8 unk_0F;
} Func020bc86cLight;

typedef struct Func020bc86cObj {
    u8 unk_000[0x1C0];
    Func020bc86cLight unk_1C0[4];
} Func020bc86cObj;

void func_020bc86c(Func020bc86cObj *arg0) {
    s32 i;
    u16 *col;

    col = &arg0->unk_1C0[0].unk_0C;
    for (i = 0; i < 4; i++) {
        if (arg0->unk_1C0[i].unk_0E == 1) {
            func_020eeb38(i, (s16) arg0->unk_1C0[i].unk_00, (s16) arg0->unk_1C0[i].unk_04, (s16) arg0->unk_1C0[i].unk_08);
            func_020eeb24(i, *col);
        }
        col += 8;
    }
}
