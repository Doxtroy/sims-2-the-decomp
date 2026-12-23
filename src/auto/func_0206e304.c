/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206E304Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func0206E304Obj;

void func_0206e304(void *arg0, s32 arg1) {
    Func0206E304Obj *obj = arg0;

    if (arg1 != 0) {
        obj->unk_04 |= 1;
        return;
    }
    obj->unk_04 &= ~1;
}
