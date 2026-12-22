#include "m2c.h"

typedef struct Func0205F3E8Obj {
    u8 unk_00[0x2C];
    s32 unk_2C[33];
    s32 unk_B0;
} Func0205F3E8Obj;

void func_0205f3e8(void *arg0) {
    Func0205F3E8Obj *obj = arg0;
    s32 *p;

    p = obj->unk_2C;
    do {
        *p = 0x80000000;
        p++;
    } while (p != &obj->unk_B0);
    obj->unk_B0 = 0x80000000;
}
