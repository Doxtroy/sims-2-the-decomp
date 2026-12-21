/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02081f88Slot {
    s32 unk_00;
    u16 unk_04;
    u8 unk_06[3];
    u8 unk_09;
    u8 unk_0A[0x42];
} Func02081f88Slot;

typedef struct Func02081f88Obj {
    u8 unk_000[0xA38];
    Func02081f88Slot unk_A38[10];
} Func02081f88Obj;

s32 func_02081f88(Func02081f88Obj *arg0, s32 arg1, s32 arg2) {
    u8 i;

    for (i = 0; i < 10; i++) {
        if (arg0->unk_A38[i].unk_09 != 0 && arg1 == arg0->unk_A38[i].unk_00) {
            if (arg2 == -1) {
                return 1;
            }
            if (arg2 == arg0->unk_A38[i].unk_04) {
                return 1;
            }
        }
    }
    return 0;
}
