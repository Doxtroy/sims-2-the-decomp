/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02112740Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02112740Obj;

s32 func_0210a4fc(s32, s32);                        /* extern */

s32 func_02112740(void *arg0, void *arg1) {
    Func02112740Obj *a = arg0;
    Func02112740Obj *b = arg1;

    if ((a == b) || (func_0210a4fc(a->unk_04, b->unk_04) == 0)) {
        return 1;
    }
    return 0;
}
