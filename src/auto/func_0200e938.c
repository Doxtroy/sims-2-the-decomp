#include "m2c.h"

typedef struct Func0200E938Obj {
    u8 unk_000[0x234];
    u16 unk_234;
} Func0200E938Obj;

u16 func_0200e938(void *arg0) {
    Func0200E938Obj *obj = arg0;

    return obj->unk_234;
}
