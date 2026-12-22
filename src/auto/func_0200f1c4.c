#include "m2c.h"

typedef struct Func0200F1C4Obj {
    u8 unk_000[0x240];
    u8 unk_240;
} Func0200F1C4Obj;

u8 func_0200f1c4(void *arg0) {
    Func0200F1C4Obj *obj = arg0;

    return obj->unk_240;
}
