#include "m2c.h"

typedef struct Func0200EA1CObj {
    u8 unk_000[0x236];
    u16 unk_236;
} Func0200EA1CObj;

u16 func_0200ea1c(void *arg0) {
    Func0200EA1CObj *obj = arg0;

    return obj->unk_236;
}
