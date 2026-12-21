#include "engine.h"
#include "m2c.h"

typedef struct Func020ECED4Src {
    u8 unk_00[2];
    u16 unk_02;
    s32 unk_04;
} Func020ECED4Src;

typedef struct Func020ECED4Dst {
    s32 unk_00;
    s32 unk_04;
} Func020ECED4Dst;

void func_020eced4(s32 arg0, s32 arg1) {
    Func020ECED4Dst *dst = (Func020ECED4Dst *) arg0;
    Func020ECED4Src *src = (Func020ECED4Src *) arg1;

    dst->unk_00 = (s32) (arg1 - (u16) (((s32) src->unk_02 >> 8) & 0x7F));
    dst->unk_04 = (s32) (src->unk_04 + (arg1 + 0x10));
}
