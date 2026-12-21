#include "m2c.h"

typedef struct Func020117D0Obj {
    u8 unk_00[0x20C];
    s8 unk_20C;
} Func020117D0Obj;

void func_020117d0(void *arg0, s8 arg1) {
    Func020117D0Obj *obj = arg0;
    obj->unk_20C         = arg1;
}
