#include "m2c.h"

typedef struct Func020586fcObj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0xC];
    s32 unk_1C;
    s32 unk_20;
} Func020586fcObj;

void func_020586fc(void *arg0) {
    Func020586fcObj *obj = arg0;

    obj->unk_08 = 3;
    obj->unk_1C = 0;
    obj->unk_20 = 8;
    obj->unk_0C = 0;
}
