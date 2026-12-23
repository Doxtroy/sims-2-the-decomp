#include "m2c.h"

typedef struct Func02068274Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02068274Obj;

s32 func_02068274(void *arg0) {
    Func02068274Obj *obj = arg0;

    if ((obj->unk_04 & 1) == 1) {
        return 1;
    }
    return 0;
}
