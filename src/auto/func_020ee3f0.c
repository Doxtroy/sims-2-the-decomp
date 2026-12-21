#include "m2c.h"

typedef struct Func020EE3F0Obj {
    u8 unk_00[0x30];
    u16 unk_30;
} Func020EE3F0Obj;

s32 func_020ee3f0(void *arg0) {
    Func020EE3F0Obj *obj = arg0;
    return obj->unk_30 * 8;
}
