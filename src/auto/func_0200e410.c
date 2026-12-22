#include "m2c.h"

typedef struct Func0200E410Obj {
    u8 unk_000[0x230];
    u16 unk_230;
} Func0200E410Obj;

u16 func_0200e410(void *arg0) {
    Func0200E410Obj *obj = arg0;

    return obj->unk_230;
}
