#include "m2c.h"

typedef struct Func020EE530Obj {
    u8 unk_00[0xC];
    u16 unk_0C;
} Func020EE530Obj;

s32 func_020ee530(void *arg0) {
    Func020EE530Obj *obj = arg0;
    return obj->unk_0C * 8;
}
