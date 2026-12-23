#include "m2c.h"

typedef struct Func020187ACObj {
    u8 unk_00[0x12];
    u8 unk_12;
} Func020187ACObj;

void func_020187ac(void *arg0, s32 arg1) {
    Func020187ACObj *obj = arg0;

    obj->unk_12 |= arg1;
}
