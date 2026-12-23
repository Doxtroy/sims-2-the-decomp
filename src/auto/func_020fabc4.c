/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fabc4Obj {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func020fabc4Obj;

void func_020fabc4(void *arg0, s32 arg1, s32 arg2) {
    Func020fabc4Obj *obj = arg0;

    obj->unk_00 = 0;
    obj->unk_02 = 0;
    obj->unk_04 = arg1;
    obj->unk_08 = arg2;
    obj->unk_0C = 0;
    obj->unk_10 = 0;
}
