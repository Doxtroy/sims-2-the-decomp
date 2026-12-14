#include "m2c.h"

typedef struct Func020EE524Obj {
    u8 unk_00[0x1C];
    u16 unk_1C;
} Func020EE524Obj;

s32 func_020ee524(void *arg0) {
    Func020EE524Obj *obj = arg0;
    return obj->unk_1C * 8;
}
