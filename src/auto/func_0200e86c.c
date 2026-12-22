#include "m2c.h"

typedef struct Func0200E86CObj {
    u8 unk_000[0x226];
    u16 unk_226;
} Func0200E86CObj;

u16 func_0200e86c(void *arg0) {
    Func0200E86CObj *obj = arg0;

    return obj->unk_226;
}
