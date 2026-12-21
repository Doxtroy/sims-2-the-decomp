/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020DB124Obj {
    u8 unk_00[0x84];
    s32 unk_84;
} Func020DB124Obj;

s32 func_020db124(void *arg0, s32 arg1) {
    Func020DB124Obj *obj = arg0;

    obj->unk_84 = arg1;
    return obj->unk_84;
}
