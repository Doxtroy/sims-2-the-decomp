#include "m2c.h"

typedef struct Func02018784Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02018784Obj;

s32 func_02018784(void *arg0) {
    Func02018784Obj *obj = arg0;

    return obj->unk_04;
}
