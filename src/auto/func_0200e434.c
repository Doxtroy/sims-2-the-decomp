#include "m2c.h"

typedef struct Func0200E434Obj {
    u8 unk_000[0x22A];
    u16 unk_22A;
} Func0200E434Obj;

u16 func_0200e434(void *arg0) {
    Func0200E434Obj *obj = arg0;

    return obj->unk_22A;
}
