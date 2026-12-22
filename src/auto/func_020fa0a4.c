#include "m2c.h"

typedef struct Func020FA0A4Obj {
    u8 unk_00[0x70];
    s32 unk_70;
} Func020FA0A4Obj;

s32 func_020fa0a4(void *arg0) {
    Func020FA0A4Obj *obj = arg0;
    return obj->unk_70;
}
