#include "m2c.h"

typedef struct Func0204D1A0Obj {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 unk_10;
} Func0204D1A0Obj;

s32 func_0204d1a0(void *arg0) {
    Func0204D1A0Obj *obj = arg0;
    u32 value            = obj->unk_10;

    if (value < 6) {
        return 3;
    }
    if (value < 10) {
        return 0;
    }
    if (value < 17) {
        return 1;
    }
    if (value < 20) {
        return 2;
    }
    return 3;
}
