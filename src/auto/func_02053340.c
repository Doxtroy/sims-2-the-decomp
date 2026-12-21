#include "m2c.h"

typedef struct Func02053340Obj {
    u8 unk_00[0x34];
    s8 unk_34;
} Func02053340Obj;

void func_02053340(void *arg0) {
    ((Func02053340Obj *) arg0)->unk_34 = 1;
}
