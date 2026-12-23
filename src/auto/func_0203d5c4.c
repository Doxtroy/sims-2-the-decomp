/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0203D5C4Obj {
    /* 0x0 */ s32 unk_00;
    /* 0x4 */ s32 unk_04;
    /* 0x8 */ s32 unk_08;
} Func0203D5C4Obj;

void func_0204681c(s32);

void func_0203d5c4(void *arg0) {
    Func0203D5C4Obj *obj = arg0;

    if (obj->unk_08 != 0) {
        func_0204681c(obj->unk_08);
        obj->unk_08 = 0;
    }
    obj->unk_00 = 0;
    obj->unk_04 = 0;
}
