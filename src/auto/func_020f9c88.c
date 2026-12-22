#include "m2c.h"

typedef struct Func020F9C88Obj {
    u8 unk_00[4];
    u16 unk_04;
} Func020F9C88Obj;

u16 func_020f9c88(void *arg0) {
    Func020F9C88Obj *obj = arg0;

    return obj->unk_04;
}
