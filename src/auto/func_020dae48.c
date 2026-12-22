#include "m2c.h"

typedef struct Func020DAE48Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020DAE48Obj;

void func_020dae48(void *arg0, s32 arg1) {
    ((Func020DAE48Obj *) arg0)->unk_04 = arg1;
}
