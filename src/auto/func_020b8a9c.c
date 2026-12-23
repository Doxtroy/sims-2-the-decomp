#include "m2c.h"

typedef struct Func020B8A9CObj {
    u8 unk_00[0xA];
    s8 unk_0A;
    s8 unk_0B;
    s8 unk_0C;
} Func020B8A9CObj;

s32 func_020b8a9c(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    Func020B8A9CObj *obj = arg0;

    obj->unk_0A = arg1;
    obj->unk_0B = arg2;
    obj->unk_0C = arg3;
    return 1;
}
