#include "m2c.h"

typedef struct Func020b3d90Obj {
    u8 unk_000[0x300];
    s8 unk_300;
    s8 unk_301;
} Func020b3d90Obj;

void func_020b3d90(void *arg0) {
    Func020b3d90Obj *obj = arg0;

    obj->unk_300 = 0;
    obj->unk_301 = 0;
}
