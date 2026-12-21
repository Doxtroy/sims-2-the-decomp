#include "m2c.h"

typedef struct Func02048FE4Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    u8 unk_14[4];
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20[8];
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
} Func02048FE4Obj;

void func_02048fe4(void *arg0) {
    Func02048FE4Obj *obj = arg0;

    obj->unk_28 = 0;
    obj->unk_2C = 0;
    obj->unk_30 = 0;
    obj->unk_34 = 0;
    obj->unk_38 = 0;
    obj->unk_3C = 0;
    obj->unk_40 = 0;
    obj->unk_44 = 0;
    obj->unk_48 = 0;
    obj->unk_4C = 0;
    obj->unk_50 = 0;
    obj->unk_54 = 0;
    obj->unk_10 = 0;
    obj->unk_18 = 0;
    obj->unk_1C = 0;
}
