#include "m2c.h"

typedef struct Func020682E4Obj {
    u8 unk_00[0x18E];
    u8 unk_18E;
} Func020682E4Obj;

u8 func_020682e4(void *arg0) {
    Func020682E4Obj *obj = arg0;

    return obj->unk_18E;
}
