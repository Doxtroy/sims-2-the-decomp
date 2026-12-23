#include "m2c.h"

typedef struct Func020B9338Obj {
    u8 unk_00[0xAC];
    u16 unk_AC;
} Func020B9338Obj;

void func_020b9338(void *arg0) {
    Func020B9338Obj *obj = arg0;

    obj->unk_AC &= ~4;
}
