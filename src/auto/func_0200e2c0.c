#include "m2c.h"

typedef struct Func0200E2C0Obj {
    u8 unk_000[0x224];
    u16 unk_224;
} Func0200E2C0Obj;

u16 func_0200e2c0(void *arg0) {
    Func0200E2C0Obj *obj = arg0;

    return obj->unk_224;
}
