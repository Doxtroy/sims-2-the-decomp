/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020D9BB4Obj {
    u16 unk_00;
    s32 unk_04;
} Func020D9BB4Obj;

s32 func_020445a0(u16);                             /* extern */

void func_020d9bb4(void *arg0, u16 arg1) {
    Func020D9BB4Obj *obj = arg0;

    obj->unk_00 = arg1;
    obj->unk_04 = func_020445a0(obj->unk_00);
}
