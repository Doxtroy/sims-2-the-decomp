#include "m2c.h"

typedef struct Func020EE550Obj {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s8 unk_24;
    /* 0x25 */ s8 unk_25;
} Func020EE550Obj;

void func_020ee550(void *arg0, s32 arg1, s32 arg2, s8 arg3, s32 arg4) {
    Func020EE550Obj *obj = arg0;

    obj->unk_20 = arg1;
    obj->unk_24 = arg3;
    obj->unk_25 = (s8) arg4;
}
