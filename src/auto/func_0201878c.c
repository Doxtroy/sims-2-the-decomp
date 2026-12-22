#include "m2c.h"

typedef struct Func0201878CObj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0201878CObj;

s32 func_0201878c(void *arg0) {
    Func0201878CObj *obj = arg0;
    return obj->unk_10;
}
