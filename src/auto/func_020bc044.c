#include "m2c.h"

typedef struct Func020BC044Obj {
    u8 unk_00[0x10];
    s8 unk_10;
} Func020BC044Obj;

s32 func_020bc044(void *arg0) {
    ((Func020BC044Obj *) arg0)->unk_10 = 1;
    return 1;
}
