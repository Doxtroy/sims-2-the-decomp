#include "m2c.h"

typedef struct Func0200E7A0Obj {
    u8 unk_000[0x228];
    u16 unk_228;
} Func0200E7A0Obj;

u16 func_0200e7a0(void *arg0) {
    Func0200E7A0Obj *obj = arg0;

    return obj->unk_228;
}
