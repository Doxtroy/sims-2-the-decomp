#include "m2c.h"

typedef struct Func0200E428Obj {
    u8 unk_000[0x22C];
    u16 unk_22C;
} Func0200E428Obj;

u16 func_0200e428(void *arg0) {
    Func0200E428Obj *obj = arg0;

    return obj->unk_22C;
}
