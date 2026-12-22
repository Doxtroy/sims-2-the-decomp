#include "m2c.h"

typedef struct Func0201879CObj {
    u8 unk_00[0x12];
    u8 unk_12;
} Func0201879CObj;

u8 func_0201879c(void *arg0) {
    Func0201879CObj *obj = arg0;

    return obj->unk_12;
}
