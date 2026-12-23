/* compiler: 2.0/sp1p5 -O1 */
#include "m2c.h"

typedef struct Func02036330Obj {
    u8 unk_00[0x2D];
    u8 unk_2D;
} Func02036330Obj;

s32 func_02036330(void *arg0, s32 arg1, u8 *arg2) {
    Func02036330Obj *obj = arg0;

    if (arg1 == 0x13) {
        obj->unk_2D = *arg2;
        return 0;
    }
    return 0;
}
