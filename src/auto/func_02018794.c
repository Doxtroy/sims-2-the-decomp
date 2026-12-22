#include "m2c.h"

typedef struct Func02018794Obj {
    u8 unk_00[8];
    s32 unk_08;
} Func02018794Obj;

s32 func_02018794(void *arg0) {
    Func02018794Obj *obj = arg0;

    return obj->unk_08;
}
