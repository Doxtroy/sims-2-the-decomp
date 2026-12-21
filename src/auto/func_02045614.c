#include "m2c.h"

typedef struct Func02045614Obj {
    u8 unk_00[0x8];
    s32 unk_08;
} Func02045614Obj;

s32 func_02045614(void *arg0) {
    Func02045614Obj *obj = arg0;
    return obj->unk_08;
}
