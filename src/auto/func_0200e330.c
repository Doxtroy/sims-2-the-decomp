#include "m2c.h"

typedef struct Func0200E330Obj {
    u8 unk_000[0x222];
    u16 unk_222;
} Func0200E330Obj;

u16 func_0200e330(void *arg0) {
    Func0200E330Obj *obj = arg0;

    return obj->unk_222;
}
