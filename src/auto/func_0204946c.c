#include "m2c.h"

typedef struct Func0204946cObj {
    u16 unk_00;
    u16 unk_02;
} Func0204946cObj;

void func_0204946c(void *arg0, s32 arg1) {
    Func0204946cObj *obj = (Func0204946cObj *) arg0;

    obj->unk_02 &= ~0x3E00;
    obj->unk_02 |= arg1 << 9;
}
