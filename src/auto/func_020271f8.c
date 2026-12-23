/* compiler: 2.0/sp1p5 -O1 */
#include "m2c.h"

typedef struct Func020271F8Obj {
    u8 unk_00[0x13];
    s8 unk_13;
} Func020271F8Obj;

s32 func_020271f8(void *arg0, s32 arg1) {
    Func020271F8Obj *obj = arg0;

    if (arg1 == 0x40) {
        obj->unk_13 = 1;
        return 0;
    }
    return 0;
}
