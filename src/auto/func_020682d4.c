#include "m2c.h"

typedef struct Func020682D4Obj {
    u8 unk_00[5];
    u8 unk_05;
} Func020682D4Obj;

u8 func_020682d4(void *arg0) {
    Func020682D4Obj *obj = arg0;
    return obj->unk_05;
}
