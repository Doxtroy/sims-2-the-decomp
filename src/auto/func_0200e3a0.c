#include "m2c.h"

typedef struct Func0200E3A0Obj {
    u8 unk_000[0x220];
    u16 unk_220;
} Func0200E3A0Obj;

u16 func_0200e3a0(void *arg0) {
    Func0200E3A0Obj *obj = arg0;

    return obj->unk_220;
}
