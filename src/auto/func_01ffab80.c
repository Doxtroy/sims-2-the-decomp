/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func01FFAB80Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func01FFAB80Obj;

s32 func_01ff9620(void *, s32, s32, s32);

s32 func_01ffab80(void *arg0, s32 arg1, s32 arg2) {
    Func01FFAB80Obj *obj = arg0;
    s32 r;
    r = func_01ff9620(obj, obj->unk_04, arg1, 0);
    if (arg2 == 0) {
        return r;
    }
    if (r == 0) {
        r = obj->unk_04;
    }
    return r;
}
