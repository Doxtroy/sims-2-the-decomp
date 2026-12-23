#include "m2c.h"

typedef struct Func020EE53CObj {
    u8 unk_00[0x20];
    s32 unk_20;
    s8 unk_24;
    s8 unk_25;
} Func020EE53CObj;

void func_020ee53c(void *arg0) {
    Func020EE53CObj *obj = arg0;

    obj->unk_20 = 0;
    obj->unk_24 = 0;
    obj->unk_25 = 0;
}
