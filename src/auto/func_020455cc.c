#include "m2c.h"

typedef struct Func020455CCObj {
    u8 unk_00[0x8];
    s32 unk_08;
} Func020455CCObj;

s32 func_020455cc(void *arg0, void *arg1, s32 arg2) {
    Func020455CCObj *fallback = arg0;
    Func020455CCObj *obj      = arg1;
    s32 value;

    value = obj->unk_08;
    if ((arg2 != 0) && (value == 0)) {
        value = fallback->unk_08;
    }
    return value;
}
