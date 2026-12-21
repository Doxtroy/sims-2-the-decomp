#include "m2c.h"

typedef struct Func020ee924Obj {
    /* 0x00 */ u8 unk_00[0x17];
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18;
} Func020ee924Obj;

s32 func_020ee924(u8 *arg0, Func020ee924Obj *arg1) {
    u8 temp_r0;

    temp_r0 = *arg0;
    switch (temp_r0) {
        case 0x4D:
            return ((arg1->unk_18 * 2) + 0x1C) & ~3;
        case 0x4A:
        case 0x56:
            return ((arg1->unk_17 * 2) + 0x1C) & ~3;
        default:
            return 0;
    }
}
