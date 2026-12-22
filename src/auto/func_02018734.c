/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func02018734Obj {
    void *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s16 unk_10;
    s8 unk_12;
    s8 unk_13;
    s8 unk_14;
    s8 unk_15;
} Func02018734Obj;

typedef struct Func02018734Src {
    s32 unk_00;
    u8 unk_04[8];
    s32 unk_0C;
} Func02018734Src;

void func_02018734(void *arg0, void *arg1, s32 arg2) {
    Func02018734Obj *obj = arg0;
    Func02018734Src *src = arg1;

    obj->unk_00 = &data_02130090;
    obj->unk_15 = 0;
    obj->unk_10 = 0;
    obj->unk_14 = 0;
    obj->unk_13 = 0;
    obj->unk_12 = 0;
    obj->unk_04 = 0;
    obj->unk_0C = 0;
    obj->unk_08 = 0;
    obj->unk_08 = arg2;
    obj->unk_04 = src->unk_00;
    obj->unk_0C = src->unk_0C;
}
