#include "m2c.h"

typedef struct Func0201863CObj {
    u8 unk_00[8];
    s32 unk_08;
} Func0201863CObj;

s32 func_0201863c(void *arg0) {
    Func0201863CObj *obj = arg0;

    return obj->unk_08;
}
