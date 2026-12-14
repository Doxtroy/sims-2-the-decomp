#include "m2c.h"

typedef struct Func02018ad0Obj {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Func02018ad0Obj;

void func_02018ad0(Func02018ad0Obj *arg0) {
    arg0->unk_0C = 0;
    arg0->unk_02 = 1;
    arg0->unk_00 = 0;
    arg0->unk_08 = 0;
    arg0->unk_04 = 0;
}
