#include "m2c.h"

typedef struct Func020ED108Obj {
    s32 unk_00;
    u8 unk_04[0x4];
    u16 unk_08;
} Func020ED108Obj;

s32 func_020ed108(void *arg0) {
    Func020ED108Obj *obj = arg0;
    return obj->unk_00 + (obj->unk_08 * 0x10);
}
