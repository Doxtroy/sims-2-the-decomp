/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020F7C48Obj {
    s16 unk_00;
    u8 unk_02[2];
    s16 unk_04;
} Func020F7C48Obj;

void func_020f7c48(void *arg0, s32 arg1, s32 arg2) {
    Func020F7C48Obj *obj = arg0;

    if (arg2 < 0) {
        obj->unk_00 = (s16) (arg1 | 0xC0);
        obj->unk_04 = (s16) (0 - arg2);
        return;
    }
    obj->unk_00 = (s16) (arg1 | 0x80);
    obj->unk_04 = (s16) arg2;
}
