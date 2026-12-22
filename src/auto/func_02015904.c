#include "m2c.h"

typedef struct Func02015904Obj {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ u8 unk_19[0x3];
    /* 0x1C */ s16 unk_1C;
} Func02015904Obj;

void func_02015904(void *arg0, s16 arg1) {
    Func02015904Obj *obj = arg0;

    obj->unk_18 = 1;
    obj->unk_1C = arg1;
}
