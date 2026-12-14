/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020ecf00Obj {
    void *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020ecf00Obj;

void func_020ecf00(void *arg0, s32 arg1, s32 arg2) {
    Func020ecf00Obj *obj = arg0;
    obj->unk_00          = &data_0212b260;
    obj->unk_04          = arg1;
    obj->unk_08          = arg2;
    obj->unk_0C          = 0;
}
