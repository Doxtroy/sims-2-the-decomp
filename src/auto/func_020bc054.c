#include "m2c.h"

typedef struct Func020BC054Obj {
    u8 unk_00[0x10];
    s8 unk_10;
} Func020BC054Obj;

s32 func_020bc054(void *arg0) {
    ((Func020BC054Obj *) arg0)->unk_10 = 0;
    return 1;
}
