#include "m2c.h"

typedef struct Func0201877CObj {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func0201877CObj;

s32 func_0201877c(void *arg0) {
    Func0201877CObj *obj = arg0;

    return obj->unk_0C;
}
