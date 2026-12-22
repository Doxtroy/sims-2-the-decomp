#include "m2c.h"

typedef struct Func020480F0Obj {
    u8 unk_000[0xE38];
    s32 unk_E38;
} Func020480F0Obj;

s32 func_020480f0(void *arg0) {
    Func020480F0Obj *obj = arg0;

    if (obj->unk_E38 != -1) {
        return 1;
    }
    return 0;
}
