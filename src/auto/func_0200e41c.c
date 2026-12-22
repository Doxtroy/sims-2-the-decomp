#include "m2c.h"

typedef struct Func0200E41CObj {
    u8 unk_000[0x22E];
    u16 unk_22E;
} Func0200E41CObj;

u16 func_0200e41c(void *arg0) {
    Func0200E41CObj *obj = arg0;

    return obj->unk_22E;
}
